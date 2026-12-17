#pragma once

// Only between completed GU frames. Destruction joins the presenter before
// the main thread starts another list or resumes gameplay.
struct LoadingScreen {
    explicit LoadingScreen(bool enabled = true);
    ~LoadingScreen();
    LoadingScreen(const LoadingScreen&) = delete;
    LoadingScreen& operator=(const LoadingScreen&) = delete;
private:
    int thread = -1;
};
