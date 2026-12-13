#include "InputRecorder.h"

#include <utility>

void InputRecorder::startRecording(const SceneData& initialState)
{
    if (playbackActive)
        return;
    
    recording.initialState = initialState;
    recording.frames.clear();

    recordingActive = true;
}

void InputRecorder::stopRecording()
{
    recordingActive = false;
}

void InputRecorder::recordFrame(float deltaTime, std::vector<InputActionEvent> actions)
{
    if (!recordingActive)
        return;

    recording.frames.push_back({deltaTime, std::move(actions)});
}

bool InputRecorder::isRecording() const
{
    return recordingActive;
}

bool InputRecorder::hasRecording() const
{
    return !recording.frames.empty();
}

const InputRecording& InputRecorder::getRecording() const
{
    return recording;
}

bool InputRecorder::startPlayback()
{
    if (recordingActive || playbackActive || !hasRecording())
        return false;

    playbackIndex = 0;
    playbackAccumulator = 0.0;
    playbackActive = true;

    return true;
}

void InputRecorder::stopPlayback()
{
    playbackActive = false;
}

bool InputRecorder::isPlayingBack() const
{
    return playbackActive;
}

void InputRecorder::updatePlayback(float deltaTime, const std::function<void(const RecordedFrame&)>& executeFrame)
{
    if (!playbackActive)
        return;

    playbackAccumulator += deltaTime;

    while (playbackActive && playbackIndex < recording.frames.size())
    {
        const auto& frame = recording.frames[playbackIndex];

        if (playbackAccumulator < frame.deltaTime)
            break;

        playbackAccumulator -= frame.deltaTime;

        executeFrame(frame);
        playbackIndex++;
    }

    if (playbackIndex >= recording.frames.size())
    {
        stopPlayback();
    }
}