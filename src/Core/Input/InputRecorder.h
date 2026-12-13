#pragma once

#include "InputRecording.h"

#include <cstddef>
#include <functional>

class InputRecorder
{
public:
    void startRecording(const SceneData& initialState);
    void stopRecording();

    void recordFrame(float deltaTime, std::vector<InputActionEvent> actions);

    bool isRecording() const;
    bool hasRecording() const;

    const InputRecording& getRecording() const;
    
    bool startPlayback();
    void stopPlayback();
    bool isPlayingBack() const;

    void updatePlayback(float deltaTime, const std::function<void(const RecordedFrame&)>& executeFrame);

private:
    InputRecording recording;
    bool recordingActive = false;
    bool playbackActive = false;
    std::size_t playbackIndex = 0;
    double playbackAccumulator = 0.0;
};