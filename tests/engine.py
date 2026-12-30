"""Script-only differential test. No per-function fixture. The original decides inputs, helper effects and what is compared.
Memory is filled on first read, so inputs depend only on what the original reads. Helpers are synthetic: they return
varied values, change memory already read and fill local out-buffers. Compared at every call and at return: target,
argument registers and stack arguments, bytes of local structures passed by address, all non-stack bytes written,
preserved registers, stack pointer and return value. Limits are listed in tests/README.md."""
import bisect,hashlib,json,mmap,re,struct,sys
from random import Random
import unicorn as u
from unicorn import x86_const as X
import iced_x86 as I
from iced_x86 import Decoder,Mnemonic as M,OpKind as K,Register as R,FlowControl as F
IMG=0;BUILD=0x30000000;STOP=0x50000000;SP=0x7010f008;SLO=0x70100000;SHI=0x70111000
ARENA=0x1000000000;AEND=ARENA+0x2000000
ARGS=(X.UC_X86_REG_RCX,X.UC_X86_REG_RDX,X.UC_X86_REG_R8,X.UC_X86_REG_R9);AN=('rcx','rdx','r8','r9')
SAVED=[getattr(X,'UC_X86_REG_'+r) for r in 'RBX RBP RSI RDI R12 R13 R14 R15'.split()]+[X.UC_X86_REG_XMM0+i for i in range(6,16)]
CLOB=[*ARGS,X.UC_X86_REG_R10,X.UC_X86_REG_R11]
FULL={R.RCX:0,R.RDX:1,R.R8:2,R.R9:3};info=I.InstructionInfoFactory();RI=I.RegisterInfo
ONEARG=set()  # filled from fingerprints.csv: helpers known to take one argument
class Skip(Exception):pass
class Bad(Exception):pass
class PE:
    def __init__(s,path):
        s.f=open(path,'rb');m=s.m=mmap.mmap(s.f.fileno(),0,access=mmap.ACCESS_READ);h=struct.unpack_from('<I',m,60)[0]
        o=h+24+struct.unpack_from('<H',m,h+20)[0];s.sec=[]
        for i in range(struct.unpack_from('<H',m,h+6)[0]):
            vs,va,rs,ra=struct.unpack_from('<IIII',m,o+40*i+8);s.sec.append((m[o+40*i:o+40*i+8].rstrip(b'\0').decode(),va,max(vs,rs),ra,rs))
        s.image_base=struct.unpack_from('<Q',m,h+48)[0];s.pdata=struct.unpack_from('<II',m,h+24+112+8*3)
        s.end=max(a+b for _,a,b,_,_ in s.sec)
    def sect(s,rva):return next((x for x in s.sec if x[1]<=rva<x[1]+x[2]),None)
    def bytes(s,rva,n):
        x=s.sect(rva)
        if not x:return b''
        o=rva-x[1];return s.m[x[3]+o:x[3]+min(o+n,x[4])]
pe=None
def load_game(path):
    global pe,IMG
    pe=PE(path);IMG=pe.image_base;return pe
_live={}
def live(va,depth=0):
    """Argument registers a direct callee may read before writing: (surely, maybe through an indirect call)."""
    if va in _live:return _live[va]
    _live[va]=(set(),set());sure,maybe=set(),set();seen={};work=[(va,frozenset())]
    while work and len(seen)<400:
        a,w=work.pop()
        while True:
            if a in seen and seen[a]<=w:break
            seen[a]=w&seen.get(a,w);b=pe.bytes(a-IMG,15)
            if not b:break
            op=Decoder(64,b,ip=a).decode()
            if op.is_invalid:break
            for r in info.info(op).used_registers():
                f=RI(r.register).full_register if r.register else None
                if f in FULL and r.access in (I.OpAccess.READ,I.OpAccess.READ_WRITE,I.OpAccess.COND_READ,I.OpAccess.READ_COND_WRITE) and FULL[f] not in w:
                    if not(op.mnemonic==M.XOR and op.op0_register==op.op1_register) and not is_spill(op):sure.add(FULL[f])
            nw=set(w)
            for r in info.info(op).used_registers():
                f=RI(r.register).full_register if r.register else None
                if f in FULL and r.access in (I.OpAccess.WRITE,I.OpAccess.READ_WRITE):nw.add(FULL[f])
            fc=op.flow_control
            if fc in (F.CALL,F.INDIRECT_CALL,F.UNCONDITIONAL_BRANCH,F.INDIRECT_BRANCH):
                t=op.near_branch_target if fc in (F.CALL,F.UNCONDITIONAL_BRANCH) else 0
                if fc==F.UNCONDITIONAL_BRANCH and abs(t-va)<4096:a=t;w=frozenset(nw);continue
                if t and depth<5:s,m=live(t,depth+1)
                else:s,m=set(),{0,1,2,3}
                sure|=s-nw;maybe|=m-nw
                if fc!=F.CALL and fc!=F.INDIRECT_CALL:break
                nw|={0,1,2,3}
            elif fc==F.CONDITIONAL_BRANCH:work.append((op.near_branch_target,frozenset(nw)))
            elif fc!=F.NEXT:break
            if len(nw)==4:break
            a=op.next_ip;w=frozenset(nw)
    _live[va]=(sure,maybe-sure);return _live[va]
def is_spill(op):return op.mnemonic==M.MOV and op.op0_kind==K.MEMORY and op.memory_base==R.RSP and op.op1_kind==K.REGISTER
class Func:
    def __init__(s,row,body):
        s.rva=row['rva'];s.base=IMG+int(s.rva,16);s.body=body;s.seed=int(hashlib.sha256(body).hexdigest()[:12],16)
        s.ops={op.ip-s.base:op for op in Decoder(64,body,ip=s.base)};s.jcc={};s.argread={};s.defs={};s.leas={};s.lea=set();s.top=SP;s.rax={};s.callregs={};s.sites=set();s.width={}
        consts={0,1};s.edges=set()
        order=sorted(s.ops)
        for n,o in enumerate(order):
            op=s.ops[o]
            if op.is_invalid or op.segment_prefix in (R.GS,R.FS):raise Skip('segment or invalid')
            name=str(op).split()[0]
            if re.search(r'(s[sd]|p[sd])$|cvt|comis',name) and not re.search('mov|xorp',name) or name.startswith('f') or name=='xchg' and op.op0_kind==K.MEMORY or name.startswith(('rep','lock','cpuid','int')):raise Skip('unsupported instruction '+name)
            if op.flow_control==F.CONDITIONAL_BRANCH:
                t=op.near_branch_target-s.base
                if t not in s.ops:raise Skip('branch leaves function')
                s.jcc[o]=(t,op.next_ip-s.base);s.edges|={(o,t),(o,op.next_ip-s.base)}
            if op.flow_control in (F.CALL,F.INDIRECT_CALL,F.INDIRECT_BRANCH) or op.flow_control==F.UNCONDITIONAL_BRANCH and op.near_branch_target-s.base not in s.ops:
                s.sites.add(o);s.callregs[o]={FULL.get(op.memory_base),FULL.get(op.memory_index)} if op.op0_kind==K.MEMORY else ({FULL.get(RI(op.op0_register).full_register)} if op.op0_kind==K.REGISTER else set())
                for q in order[n+1:n+7]:
                    a=[r for r in info.info(s.ops[q]).used_registers() if r.register and RI(r.register).full_register==R.RAX]
                    if a:s.width[o]=min(RI(r.register).size for r in a);break
            for k in range(op.op_count):
                if op.op_kind(k) in (K.IMMEDIATE8,K.IMMEDIATE16,K.IMMEDIATE32,K.IMMEDIATE8TO16,K.IMMEDIATE8TO32,K.IMMEDIATE8TO64,K.IMMEDIATE32TO64):
                    if op.op0_register!=R.RSP:v=op.immediate(k);consts|={v,v+1,v-1}
            d={}
            for r in info.info(op).used_registers():
                f=RI(r.register).full_register if r.register else None
                if r.access in (I.OpAccess.WRITE,I.OpAccess.READ_WRITE,I.OpAccess.COND_WRITE,I.OpAccess.READ_COND_WRITE):
                    if f in FULL:d[FULL[f]]=RI(op.op0_register).size if op.op0_kind==K.REGISTER and RI(op.op0_register).full_register==f else 8
            s.defs[o]=d
            s.argread[o]={FULL[RI(r.register).full_register] for r in info.info(op).used_registers() if r.register and RI(r.register).full_register in FULL and r.access in (I.OpAccess.READ,I.OpAccess.READ_WRITE,I.OpAccess.COND_READ,I.OpAccess.READ_COND_WRITE)}
            rd=wr=0
            for r in info.info(op).used_registers():
                if r.register and RI(r.register).full_register==R.RAX:
                    if r.access in (I.OpAccess.READ,I.OpAccess.READ_WRITE,I.OpAccess.COND_READ,I.OpAccess.READ_COND_WRITE):rd=1
                    if r.access in (I.OpAccess.WRITE,I.OpAccess.READ_WRITE,I.OpAccess.COND_WRITE,I.OpAccess.READ_COND_WRITE):wr=RI(op.op0_register).size if op.op0_kind==K.REGISTER else 8
            if op.mnemonic==M.XOR and op.op0_register==op.op1_register:rd=0
            s.rax[o]=(rd,wr)
            if op.mnemonic==M.LEA:s.leas[op.next_ip-s.base]=getattr(X,'UC_X86_REG_'+str_reg(op.op0_register))
        if not s.sites and not s.jcc:raise Skip('no calls or branches')
        s.consts=sorted(consts);sure,maybe=live(s.base);s.params=sorted(sure);s.maybe=sorted(maybe);s.kinds=set();s.ambiguous=set();s.ret=None
        s.pmax=max(s.params,default=-1)+1
def str_reg(r):return {v:k for k,v in vars(R).items() if isinstance(v,int)}[r]
def value(rng,n,consts):
    k=rng.random()
    if n==8:
        if k<.72:return ptr(rng)
        if k<.84:return 0
        if k<.94:return rng.choice(consts)&(1<<64)-1
        return rng.getrandbits(64)
    if k<.5:return rng.choice(consts)&(1<<8*n)-1
    if k<.7:return rng.randrange(6)
    if k<.78:return (1<<8*n)-1
    if k<.84:return 1<<(8*n-1)
    return rng.getrandbits(8*n)
SWEEP=10_000_000   # cases from here on also put plain numbers in the four argument registers, even where the analysis found no argument
def sweepregs(rng,consts,regs,n):
    regs=list(regs);hit={n%4} if n%3 else {i for i in range(4) if rng.random()<.5}
    for i in hit:
        v=[0,0,1,(1<<32)-1,(1<<64)-1,rng.choice(consts)&(1<<64)-1,rng.randrange(8),rng.getrandbits(32),rng.getrandbits(64),rng.getrandbits(32)<<32][n//4%10];regs[i]=v
    return regs
def ptr(rng):return ARENA+0x100000+0x1000*rng.randrange(40)+0x10*rng.randrange(3)
def fill(page):return Random(page*7+3).randbytes(4096)
class World:
    """case None: run the original and record a case. Otherwise replay that case on another image."""
    def __init__(s,f,index,case=None,code=None,base=None):
        s.f,s.orig=f,case is None;s.base=base or f.base;s.code=code or f.body;s.rng=Random(f.seed*1000003+index)
        s.case=case or dict(init={},rets=[],muts=[],outs=[],regs=[],index=index);s.n=0;s.trace=[];s.cov=set();s.written=set()
        m=s.m=u.Uc(u.UC_ARCH_X86,u.UC_MODE_64);s.maps=set();s.known=set();s.sk=set();s.fresh=set();s.reads={};s.prev=None;s.defs={};s.count=0;s.hit=None;s.err=None
        m.mem_map(SLO,SHI-SLO);m.mem_write(SLO,Random(index*2+s.orig).randbytes(SHI-SLO));s.exec=[]
        s.map(s.base,len(s.code)+16);m.mem_write(s.base,s.code);m.mem_map(STOP,4096);m.mem_write(SP,struct.pack('<Q',STOP));s.sk|=set(range(SP,SP+8))
        if s.orig:
            for i in range(4):
                s.case['regs'].append(value(s.rng,8,f.consts) if i in f.params and s.rng.random()<.25 else ptr(s.rng))
            if index>=SWEEP:s.case['regs']=sweepregs(s.rng,f.consts,s.case['regs'],index-SWEEP)
        for r,v in zip(ARGS,s.case['regs']):m.reg_write(r,v)
        m.reg_write(X.UC_X86_REG_RSP,SP)
        for j,r in enumerate(SAVED):m.reg_write(r,0x5bad00000000+index*64+j)
        for r in (X.UC_X86_REG_RAX,X.UC_X86_REG_R10,X.UC_X86_REG_R11):m.reg_write(r,s.rnd(r))
        s.before=[m.reg_read(r) for r in SAVED];s.unread=set();s.intact={0,1,2,3};s.raxw=('entry',0);s.raxr=False;s.lastcall=-1;s.stk={};s.locals=[]
        m.hook_add(u.UC_HOOK_MEM_UNMAPPED,s.unmapped);m.hook_add(u.UC_HOOK_CODE,s.step)
        m.hook_add(u.UC_HOOK_MEM_WRITE,s.store)
        if s.orig:m.hook_add(u.UC_HOOK_MEM_READ,s.load)
    def rnd(s,k):return Random(s.case['index']*4099+s.n*64+k+(7 if s.orig else 0)).getrandbits(62)|1<<62
    def map(s,a,n):
        for p in range(a&~4095,a+n,4096):
            if p in s.maps:continue
            s.maps.add(p);s.m.mem_map(p,4096)
            if ARENA-0x100000<=p<AEND or IMG<=p<IMG+pe.end:
                b=bytearray(fill(p));x=pe.sect(p-IMG) if p<ARENA else None
                if x and x[0]=='.rdata':b[:]=pe.bytes(p-IMG,4096).ljust(4096,b'\0')
                elif not s.orig:
                    for q,v in s.pages.get(p,()):b[q]=v
                s.m.mem_write(p,bytes(b))
    @property
    def pages(s):
        if '_p' not in s.case:
            d={}
            for a,v in s.case['init'].items():d.setdefault(a&~4095,[]).append((a&4095,v))
            s.case['_p']=d
        return s.case['_p']
    def unmapped(s,m,kind,a,n,v,_):
        if kind==u.UC_MEM_FETCH_UNMAPPED:
            if not(ARENA-0x100000<=a<AEND or IMG<=a<IMG+pe.end):s.err=f'call to bad address {a:#x}';return False
            s.map(a,1);return True
        if ARENA-0x100000<=a<AEND or IMG<=a<IMG+pe.end:s.map(a,n);return True
        s.err=f'bad address {a:#x}';return False
    def data(s,a):return not SLO<=a<SHI
    def load(s,m,kind,a,n,v,_):
        if s.data(a):
            s.map(a,n);x=pe.sect(a-IMG) if IMG<=a<IMG+pe.end else None
            if x and x[0]=='.rdata':return
            s.reads[(a,n)]=1;todo=[i for i in range(a,a+n) if i not in s.known]
            if not todo:return
            if len(todo)==n:
                b=b''.join(value(s.rng,min(n,8),s.f.consts).to_bytes(min(n,8),'little') for _ in range(max(1,n//8)));m.mem_write(a,b)
            b=m.mem_read(a,n)
            for i in todo:s.case['init'][i]=b[i-a]
            s.known.update(todo)
        else:
            todo=[i for i in range(a,a+n) if i not in s.sk]
            if not todo:return
            for call,path,p,e in reversed(s.locals):
                if p<=a and a+n<=p+e:
                    b=bytearray(b''.join(value(s.rng,min(n,8),s.f.consts).to_bytes(min(n,8),'little') for _ in range(max(1,n//8))));old=m.mem_read(a,n)
                    for i in range(n):
                        if a+i in s.sk:b[i]=old[i]
                        else:s.case['outs'][call].append((path,a+i-p,b[i]))
                    m.mem_write(a,bytes(b));s.sk.update(todo);return
            s.err='reads uninitialized stack';m.emu_stop()
    def store(s,m,kind,a,n,v,_):
        if s.data(a):
            s.map(a,n);x=pe.sect(a-IMG) if IMG<=a<IMG+pe.end else None
            if x and x[0] in ('.rdata','.text') or s.base<=a<s.base+len(s.code) or a<ARENA-0x100000 and not x:s.err='write to constant memory';m.emu_stop();return
            s.written.update(range(a,a+n));s.known.update(range(a,a+n))
        else:
            if a>=SP and not SP+8<=a<SP+40:s.err='write above frame';m.emu_stop();return
            s.sk.update(range(a,a+n));s.fresh.update(range(a,a+n))
            if s.orig and s.prev is not None:
                o=s.f.ops.get(s.prev)
                if o is not None and o.op0_kind==K.MEMORY and o.memory_base==R.RSP:s.stk[a]=n
    def step(s,m,pc,size,_):
        s.count+=1;off=pc-s.base;f=s.f
        if s.count>4000:s.err='instruction limit';m.emu_stop();return
        if s.orig:
            p=s.prev
            if p is not None:
                if p in f.jcc:s.cov.add((p,off))
                s.unread-=f.argread[p]
                for r,w in f.defs[p].items():s.defs[r]=w;s.intact.discard(r);s.unread.add(r)
                rd,wr=f.rax[p]
                if rd:s.raxr=True
                if wr:s.raxw=(p,wr);s.raxr=False
                if off in f.leas and p+f.ops[p].len==off:
                    v=m.reg_read(f.leas[off])
                    if SLO<=v<SP:f.lea.add(v)
        if 0<=off<len(s.code):
            s.prev=off;return
        s.hit=pc;m.emu_stop()
    def ext(s,p):
        l=sorted(s.f.lea);i=bisect.bisect_right(l,p);return min(l[i] if i<len(l) else SP,s.ptop,p+0x300)-p
    def snap(s):
        a=sorted(s.written);out={}
        for i in a:out[i]=s.m.mem_read(i,1)[0]
        return out
    def helper(s,pc):
        m,f,n=s.m,s.f,s.n;sp=m.reg_read(X.UC_X86_REG_RSP)
        if sp%16!=8 or not SLO+4096<sp<=SP:raise Bad('stack misaligned at call')
        tail=sp==SP
        if tail and [m.reg_read(r) for r in SAVED]!=s.before:raise Bad('saved register changed before tail call')
        regs=[m.reg_read(r) for r in ARGS]
        if s.orig:
            site=s.prev;op=f.ops[site]
            if n==0:s.ptop=min(s.pushes())
            use={}
            if op.op0_kind in (K.NEAR_BRANCH64,):
                sure,maybe=live(pc)
                for r in range(4):
                    if r in sure and (r in s.defs or r in s.intact) :use[r]=s.defs.get(r,8)
                    elif r in s.unread:
                        if any(r in q for q in f.argread.values()):f.ambiguous.add((site,AN[r]))
                        use[r]=s.defs[r]
                    elif pc not in ONEARG and r in maybe and (r in s.defs or r in s.intact and r in f.params):f.ambiguous.add((site,AN[r]))
            else:
                for r,w in s.defs.items():
                    if r not in f.callregs[site]:use[r]=w
                for r in s.intact&set(f.params)|(s.intact&set(f.maybe)):
                    if r not in use and r not in f.callregs[site]:f.ambiguous.add((site,AN[r]))
                    if r not in use and r not in f.callregs[site]:use[r]=8
            sa=[];k=0
            while sp+0x28+8*k in s.stk and sp+0x28+8*k not in f.lea and not tail:sa.append(s.stk[sp+0x28+8*k]);k+=1
            spec=dict(pc=pc,regs=sorted(use.items()),stack=sa,locals=[]);s.case.setdefault('spec',[]).append(spec)
        else:
            if n>=len(s.case['spec']):raise Bad(f'extra call to {pc:#x}')
            spec=s.case['spec'][n]
            if pc!=spec['pc']:raise Bad(f'call {n+1}: target {pc:#x}, expected {spec["pc"]:#x}')
        vals=[('r%d'%r,regs[r],w) for r,w in spec['regs']]+[('s%d'%k,struct.unpack('<Q',m.mem_read(sp+0x28+8*k,8))[0],w) for k,w in enumerate(spec['stack'])]
        args={};paths={}
        if s.orig:s.case['outs'].append([])
        for name,v,w in vals:
            label=AN[int(name[1])] if name[0]=='r' else f'stack argument {int(name[1])+5}'
            if w==8 and SLO<=v<SP:args[label]='local';paths[name]=v
            else:args[label]=v&(1<<8*w)-1
        cont={}
        if s.orig:
            for name,p in list(paths.items()):
                e=s.ext(p);b=m.mem_read(p,max(e,1));off=0
                while off<e:
                    if off%8==0 and off+8<=e and all(p+off+j in s.fresh for j in range(8)):
                        q=struct.unpack('<Q',b[off:off+8])[0]
                        if SLO<=q<SP and (p+off)<s.ptop:
                            spec['locals'].append((name,off,8,1));cont[f'{name}+{off:#x}']='local'
                            if f'{name}.{off}' not in paths:paths[f'{name}.{off}']=q
                            off+=8;continue
                    if p+off in s.fresh:spec['locals'].append((name,off,1,0));cont[f'{name}+{off:#x}']=b[off]
                    off+=1
            for name,q in paths.items():
                if '.' not in name:continue
                e=s.ext(q);b=m.mem_read(q,max(e,1))
                for off in range(e):
                    if q+off in s.fresh:spec['locals'].append((name,off,1,0));cont[f'{name}+{off:#x}']=b[off]
        else:
            for name,off,w,isptr in spec['locals']:
                if name not in paths:cont[f'{name}+{off:#x}']='argument is not a local buffer';continue
                q=paths[name]+off
                if isptr:
                    v=struct.unpack('<Q',m.mem_read(q,8))[0];ok=SLO<=v<SP;cont[f'{name}+{off:#x}']='local' if ok else v
                    if ok:paths[f'{name}.{off}']=v
                else:cont[f'{name}+{off:#x}']=m.mem_read(q,1)[0]
        s.trace.append(dict(target=hex(pc),args=args,buffers=cont,writes=s.snap()))
        if s.orig:
            muts=[]
            if s.reads and s.rng.random()<.4:
                keys=sorted(s.reads)
                for _ in range(s.rng.randrange(1,4)):
                    a,w=s.rng.choice(keys)
                    if w<=8:muts.append((a,value(s.rng,w,f.consts).to_bytes(w,'little')))
            s.case['muts'].append(muts)
            for name,p in paths.items():
                e=s.ext(p)
                s.locals.append((n,name,p,e));s.fresh-=set(range(p,p+e))
                if s.rng.random()<.65:s.sk-=set(range(p,p+e))
            w=f.width.get(site,8);v=value(s.rng,w,f.consts)
            if w==1 and s.rng.random()<.5:v=0
            s.case['rets'].append(v|(s.rng.getrandbits(64)&~((1<<8*w)-1)))
        else:
            for name,off,b in s.case['outs'][n]:
                if name in paths:m.mem_write(paths[name]+off,bytes([b]))
        for a,b in s.case['muts'][n]:s.map(a,len(b));m.mem_write(a,b);s.known.update(range(a,a+len(b)))
        for r in CLOB:m.reg_write(r,s.rnd(r))
        m.mem_write(sp+8,Random(s.case['index']+n).randbytes(32)) if not tail else None
        m.reg_write(X.UC_X86_REG_RAX,s.case['rets'][n]);s.n+=1;s.defs={};s.unread=set();s.intact=set();s.stk={};s.raxw=('call',8);s.raxr=False
        ret=struct.unpack('<Q',m.mem_read(sp,8))[0];m.reg_write(X.UC_X86_REG_RSP,sp+8);return ret
    def pushes(s):
        # Lowest saved-register push marks the top of the locals.
        if not hasattr(s.f,'_push'):
            n=0
            for o in sorted(s.f.ops):
                if s.f.ops[o].mnemonic!=M.PUSH:break
                n+=1
            s.f._push={SP-8*n}
        return s.f._push
    def run(s):
        m=s.m;pc=s.base
        while True:
            s.hit=None
            try:m.emu_start(pc,0,count=0)
            except u.UcError as e:
                if s.hit is None:raise Bad(s.err or str(e))
            if s.err:raise Bad(s.err)
            if s.hit is None:raise Bad('stopped unexpectedly')
            pc=s.hit
            if pc==STOP:break
            pc=s.helper(pc)
            if pc==STOP:break
        if m.reg_read(X.UC_X86_REG_RSP)!=SP+8:raise Bad('stack pointer wrong at return')
        if [m.reg_read(r) for r in SAVED]!=s.before:raise Bad('saved register changed')
        rax=m.reg_read(X.UC_X86_REG_RAX)
        if s.orig:s.f.kinds.add('call' if s.raxw[0]=='call' and not s.raxr else 'scratch' if s.raxr or s.raxw[0]=='entry' else s.raxw[1]);s.case['rax']=rax
        elif s.n!=len(s.case['spec'] if 'spec' in s.case else []):raise Bad(f'only {s.n} of {len(s.case["spec"])} calls made')
        s.trace.append(dict(result=rax,writes=s.snap()));return s.trace
def record(f,i):
    w=World(f,i)
    try:t=w.run()
    except Bad:return None
    w.case['trace']=t;w.case.setdefault('spec',[]);w.case['cov']=w.cov;return w.case
def decide(f):
    k=f.kinds;num={x for x in k if isinstance(x,int)}
    if num:f.ret=min(num)
    elif k=={'call'}:f.ret=8
    else:f.ret=0
    if num and 'scratch' in k:raise Skip('unclear return value')
def differ(f,case,code,base):
    """None when equal, otherwise the first difference in words."""
    try:t=World(f,case['index'],case,code,base).run()
    except Bad as e:return str(e)
    for n,(a,b) in enumerate(zip(case['trace'],t)):
        where=f'at call {n+1} ({a["target"]})' if 'target' in a else 'at return'
        for k in ('args','buffers','writes'):
            if k in a and a[k]!=b[k]:
                x=next(q for q in [*a[k],*b[k]] if a[k].get(q)!=b[k].get(q));h=lambda v:hex(v) if isinstance(v,int) else str(v)
                return f'{where}: {dict(args="argument",buffers="local buffer byte",writes="memory byte written at")[k]} {h(x)}: expected {h(a[k].get(x))}, got {h(b[k].get(x))}'
        if 'result' in a and f.ret and (a['result']^b['result'])&((1<<8*f.ret)-1):
            q=(1<<8*f.ret)-1;return f'{where}: result expected {a["result"]&q:#x}, got {b["result"]&q:#x}'
    return None
def corpus(f,want=400,limit=9000):
    """Random search for valid inputs until every branch direction is covered."""
    got=[];cov=set();sites=set();tried=0
    for i in range(limit):
        c=record(f,i);tried+=1
        if c is None:
            if tried==600 and len(got)<30:raise Skip('too few valid inputs')
            continue
        new=c['cov']-cov;cov|=c['cov']
        if new or len(got)<want:got.append(c)
        if len(got)>=want and cov==f.edges:break
    if cov!=f.edges:raise Skip(f'only {len(cov)} of {len(f.edges)} branch directions reached')
    if f.ambiguous:raise Skip('unclear arguments '+str(sorted(f.ambiguous)[:2]))
    decide(f);return got,tried
def mutants(f):
    """One small change per instruction where it can matter."""
    for o,op in f.ops.items():
        b=bytearray(f.body);c=I.Decoder(64,f.body[o:],ip=f.base+o);c.decode();co=c.get_constant_offsets(op)
        if o in f.jcc:
            q=o+(1 if b[o]==0x0f else 0);b[q]^=1;yield f'{o:#x} inverted branch',bytes(b);continue
        if str(op).startswith('set'):
            q=o+op.len-2;q=next(i for i in range(o,o+op.len) if b[i]==0x0f)+1;b[q]^=1;yield f'{o:#x} inverted flag',bytes(b);continue
        if o in f.sites and op.op0_kind==K.NEAR_BRANCH64:b[o+1]^=16;yield f'{o:#x} wrong target',bytes(b);continue
        if co.has_displacement and op.memory_base not in (R.RSP,) and op.mnemonic!=M.NOP:
            q=o+co.displacement_offset;d=bytearray(b);d[q]^=8;yield f'{o:#x} wrong offset',bytes(d)
        if co.has_immediate and op.op0_register!=R.RSP and op.flow_control==F.NEXT:
            q=o+co.immediate_offset;d=bytearray(b);d[q]^=1;yield f'{o:#x} wrong constant',bytes(d)
def qualify(row,body):
    f=Func(row,body);cases,tried=corpus(f)
    for c in cases:
        d=differ(f,c,f.body,f.base)
        if d:raise Skip('original disagrees with itself: '+d)
    killed=[];alive=[]
    for label,code in mutants(f):
        why=next((d for d in (differ(f,c,code,f.base) for c in cases) if d),None);(killed if why else alive).append(label)
    if len(killed)<5 or len(alive)>max(1,.1*(len(killed)+len(alive))):raise Skip(f'tests too weak: {len(killed)} wrong variants caught, {len(alive)} missed {alive[:4]}')
    return f,cases,dict(params=[AN[i] for i in f.params],result_bytes=f.ret,edges=len(f.edges),sites=len(f.sites),valid=len(cases),tried=tried,killed=len(killed),missed=alive)
def sweep(f,image,want=400,limit=2000):
    """Plain numbers, above all zero, as arguments. Inputs the original cannot handle are left out."""
    k=0
    for i in range(SWEEP,SWEEP+limit):
        c=record(f,i)
        if c is None or differ(f,c,f.body,f.base):continue
        k+=1;d=differ(f,c,image,BUILD)
        if d:return d,k,i
        if k>=want:break
    return None,k,None
def fulltest(f,image,cases,count,start=100000):
    """Corpus first, then count seeded pairs. Returns first failure or evidence."""
    n=0;dig=hashlib.sha256();cov=set();sites=set();i=start
    def one(c):
        d=differ(f,c,image,BUILD)
        if d is None:dig.update(json.dumps([c['index'],[[t.get('target'),t.get('args'),sorted(t['writes'].items()),t.get('buffers')] for t in c['trace']],c['trace'][-1]['result']&((1<<8*f.ret)-1)],sort_keys=True).encode())
        return d
    for c in cases:
        d=one(c)
        if d:return dict(first_failure=d,case=c['index'],pairs=n)
        n+=1;cov|=c['cov']
    done=0
    while done<count and i<start+count*12:
        c=record(f,i);i+=1
        if c is None:continue
        d=one(c)
        if d:return dict(first_failure=d,case=c['index'],pairs=n)
        n+=1;done+=1;cov|=c['cov']
    d,k,i=sweep(f,image)
    if d:return dict(first_failure=d,case=i,pairs=n)
    return dict(first_failure=None,pairs=n,number_arguments=k,edges=len(cov),of=len(f.edges),sha256=dig.hexdigest())
