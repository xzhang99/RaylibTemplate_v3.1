#include "raylib.h"
#include "raymath.h"
#include <string>
#include <algorithm>
#include <ranges>
#include <vector>

constexpr auto WINDOW_WIDTH = 1080;
constexpr auto WINDOW_HEIGHT = 720;
constexpr auto BACKGROUND_COLOR = BLACK;

class Game{

	void update([[maybe_unused]] float dt){

	}

	void render() const{
		BeginDrawing();
		ClearBackground(BACKGROUND_COLOR);
		EndDrawing();
	}

public:
	Game(std::string title, int width, int height, int fps = 0){
		InitWindow(width, height, title.c_str());
		if(fps < 1){
			int hz = GetMonitorRefreshRate(GetCurrentMonitor());
			SetTargetFPS(hz > 0 ? hz : 60); // default to 60 FPS if monitor refresh rate is unknown
		} else{
			SetTargetFPS(fps);
		}
	}

	~Game(){
		CloseWindow();
	}

	void run(){
		while(!WindowShouldClose()){
			auto dt = GetFrameTime();
			update(dt);
			render();
		}
	}
};
