#include "StartTutorialLessonCommand_Execute.h"

// Returns 0 immediately if the tutorial command guard is nonzero. Otherwise it
// retrieves the tutorial service, reports a diagnostic if the service pointer
// is null, unpacks the command's small string, and starts the lesson.
extern "C" EU5_ABI unsigned int StartTutorialLessonCommand_Execute(CStartTutorialLessonCommand* command)
{
    constexpr unsigned int kMissingMessageLength = 0x1Eu;
    constexpr unsigned int kMissingServiceReportCode = 0x64u;
    constexpr unsigned int kReportSeverity = 3u;
    constexpr unsigned int kReportCategory = 4u;
    constexpr unsigned int kSmallStringHeapFlag = 0x80u;
    constexpr unsigned int kSmallStringInlineLengthMask = 0x0Fu;

    if (gTutorialCommandGuard != 0u) {
        return 0u;
    }

    CTutorialService* service = *GetTutorialServiceSlot(&gTutorialServiceSlot);

    TutorialLessonFrame frame;

    if (service == nullptr) {
        frame.text.data = kMissingTutorialServiceMessage;
        frame.text.length = kMissingMessageLength;
        frame.text.tag = 0;
        frame.reportCode = kMissingServiceReportCode;
        ReportMissingService(kReportSeverity, kReportCategory, &frame.text, 0u, frame.reportCode);
    }

    unsigned int flags = command->lessonName.flags;
    const char* textData;
    unsigned int textLength;
    if ((flags & kSmallStringHeapFlag) != 0u) {
        textLength = command->lessonName.heapLength;
        textData = command->lessonName.heapData;
    } else {
        textData = reinterpret_cast<const char*>(&command->lessonName);
        textLength = flags & kSmallStringInlineLengthMask;
    }

    frame.text.data = textData;
    frame.text.length = textLength;
    frame.text.tag = 0;

    return StartTutorialLesson(service, &frame.text);
}
