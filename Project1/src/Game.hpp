#include "raylib.h"
#include "raymath.h"
#include <string>
#include <vector>
#include <algorithm>
#include <iterator>
constexpr auto WINDOW_TITLE = "SPACE SHOOTER";
constexpr auto WINDOW_WIDTH = 1080;
constexpr auto WINDOW_HEIGHT =720;
constexpr auto BACKGROUND_COLOR = DARKBLUE;
constexpr int PLAYER_WIDTH = 50;
constexpr int PLAYER_HEIGHT = 50;
struct Player{
	int maxLives = 3;
	float speed = 300.0f;

	Color color = BLUE;
	Rectangle boundingBox;
	Vector2 position;


	void Rectangle(){
		boundingBox = {position.x, position.y, PLAYER_WIDTH, PLAYER_HEIGHT};
	}
	void update(float dt){
		if(IsKeyDown(KEY_RIGHT)){
			position.x += speed * dt;
		}
		if(IsKeyDown(KEY_LEFT)){
			position.x -= speed * dt;
		}
		if(IsKeyDown(KEY_UP)){
			position.y -= speed * dt;
		}
		if(IsKeyDown(KEY_DOWN)){
			position.y += speed * dt;
		}

		position.x = std::clamp(position.x, 0.0f, static_cast<float>(WINDOW_WIDTH - PLAYER_WIDTH));
		position.y = std::clamp(position.y, 0.0f, static_cast<float>(WINDOW_HEIGHT - PLAYER_HEIGHT));
	}

	void takeDamage(){
		maxLives--;
	}	
	void render() const{
		DrawRectangle(position.x, position.y, PLAYER_WIDTH, PLAYER_HEIGHT, color);
	}

	void reset(){
		position = {WINDOW_WIDTH / 2.0F, WINDOW_HEIGHT - PLAYER_HEIGHT};
		maxLives = 3;
	}
};
struct Enemy{
	std::vector <Rectangle> enemies;
	Color color = RED;
	float speed = 100.0f;
	float acceleration;
	Rectangle boundingBox;
	Vector2 position;
	float width;
	float height;
	void update(float dt){
		acceleration = (GetRandomValue(0, 10));
		for(auto &enemy : enemies){
			enemy.y += speed * acceleration * dt;
			if(enemy.y > WINDOW_HEIGHT){
				enemy.x = static_cast<float>(GetRandomValue(0, WINDOW_WIDTH - enemy.width));
				enemy.y = (height);
			}
		}
	}

	void render() const{
		for(auto& enemy : enemies){
			DrawRectangle(enemy.x, enemy.y, enemy.width, enemy.height, color);
		}
	}

	void reset(){
		enemies.clear();
		auto generateEnemy =[]() {
			return Rectangle{
				static_cast<float>(GetRandomValue(0, WINDOW_WIDTH - 50)),
				static_cast<float>(GetRandomValue(0, WINDOW_HEIGHT / 2)),
				static_cast<float>(GetRandomValue(20, 50)),
				static_cast<float>(GetRandomValue(20, 50))
			};
			};
		std::generate_n(std::back_inserter(enemies), 10, generateEnemy);
	}
};

struct Stars{
	std::vector<Vector2> stars;
	float speed = 200.0f;
	Color color = RAYWHITE;

	void update(float dt){
		for(auto &star : stars){
			star.y += speed * dt;
			if(star.y > WINDOW_HEIGHT){
				star.x = static_cast<float>(GetRandomValue(0, WINDOW_WIDTH));
				star.y = static_cast<float>(0);
			}
		}
	
	}

	void render() const{
		for(const auto&star :stars){
			DrawPoly(star, 6, 3, 0.0f, color);
		}
		
	}

	void reset(){
			stars.clear();
			auto generateStar = []() {
				return Vector2{
					static_cast<float>(GetRandomValue(0, WINDOW_WIDTH)),
					static_cast<float>(GetRandomValue(0, WINDOW_HEIGHT))
				};
				};
			std::generate_n(std::back_inserter(stars), 100, generateStar);
	}
};

struct Bullet{
	std::vector<Rectangle> bullets;
	Color color = YELLOW;
	float speed = 500.0f;
	void update(float dt){
		for(auto &bullet : bullets){
			bullet.y -= speed * dt;
		}
	}
	void render() const{
		for(const auto &bullet : bullets){
			DrawRectangleRec(bullet, color);
		}
	}
	void reset(){
		
	}
};

enum GameState{
	PLAYING,
	GAMEOVER
};

class Game{
	Player player;
	Enemy enemy;
	Stars stars;
	GameState gameState = PLAYING;

	/*Bullet bullet;*/
	void update(float dt){
			checkCollision();
			player.update(dt);
			enemy.update(dt);
			stars.update(dt);
		if(gameState == GAMEOVER){
			checkInput();
		}
		
		/*bullet.update(dt);*/
	}

	void render(){
		BeginDrawing();
		ClearBackground(BACKGROUND_COLOR);
		if(gameState == PLAYING){
			renderUI();
			player.render();
			enemy.render();
			stars.render();
		}
		if(gameState == GAMEOVER){
			/*renderUI();*/
		}
		
	
		EndDrawing();
	}

	void renderUI(){
		if(GameState :: PLAYING){
			DrawText(TextFormat("Lives: %d", player.maxLives), 10, 10, 20, WHITE);
		} /*else if(GameState :: GAMEOVER){
			DrawText("Press R to Restart", WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 2, 20, WHITE);
			DrawText("Press ESC to quit the game", WINDOW_WIDTH / 2 - 159, (WINDOW_HEIGHT / 2 + 50),20, WHITE);
		}*/
	}

	void checkCollision(){
		for(const auto &enemyRect : enemy.enemies){
			if(CheckCollisionRecs(player.boundingBox, enemyRect)){
				player.takeDamage();
				if(player.maxLives <= 0){
					gameState = GAMEOVER;
				}
			}
		}
	}

	void checkInput(){
		if(GameState :: GAMEOVER){
			if(IsKeyPressed(KEY_ESCAPE)){
				CloseWindow();
			} else if(IsKeyPressed(KEY_R)){
				reset();
				gameState = PLAYING;
			}
		}
	}

	void reset(){
		player.reset();
		enemy.reset();
		stars.reset();
		/*bullet.reset();*/
	}
public:
	Game(const std::string& title, int width, int height, int fps = 0){		
		InitWindow(width, height, title.c_str());
		reset();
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
