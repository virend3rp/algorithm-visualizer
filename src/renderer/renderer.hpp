#pragma once
#include <raylib.h>
#include "../state/visualizer_state.hpp"

// Pure rendering layer — reads state, draws to screen, returns UI events
struct UIEvent {
    enum Type { NONE, SET_MODE, SET_SORT_ALGO, SET_GRAPH_ALGO, SET_PATH_ALGO,
                PLAY_PAUSE, STEP, RESET, SPEED_UP, SPEED_DOWN };
    Type type = NONE;
    int value = 0;
};

class Renderer {
public:
    static constexpr int W = 1200;
    static constexpr int H = 720;

    void draw(const VisualizerState& state);
    UIEvent handle_input(const VisualizerState& state);

private:
    void draw_sorting(const VisualizerState& state);
    void draw_graph(const VisualizerState& state);
    void draw_pathfinding(const VisualizerState& state);
    void draw_toolbar(const VisualizerState& state);

    UIEvent check_button(Rectangle rect, const char* label, Color color);
};
