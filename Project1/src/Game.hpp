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

	Rectangle getbounds(){
		boundingBox = {position.x, position.y, PLAYER_WIDTH, PLAYER_HEIGHT};
		return boundingBox;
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
	float height;
	float width;
	int acceleration;
	int minEnemyNumber = 10;
	Rectangle boundingBox;
	Vector2 position;

	static Rectangle createEnemy(){
		float width = (static_cast<float>(GetRandomValue(30, 80)));
		float height = (static_cast<float>(GetRandomValue(30, 80)));
		float x = static_cast<float>(GetRandomValue(0, WINDOW_WIDTH - static_cast<int>(width)));
		float y = static_cast<float>(0);
		return Rectangle{x, y, width, height};
	}

	Rectangle getbounds(){
		boundingBox = {position.x, position.y, width, height};
		return boundingBox;
	}

	void update(float dt){
		;

		for(auto& enemy : enemies){
			acceleration = (GetRandomValue(5, 10));
			enemy.y += speed * dt * acceleration;
		}
		std::erase_if(enemies, [](const Rectangle& enemy){
			return enemy.y > WINDOW_HEIGHT;
					  });
		
		while(enemies.size() < minEnemyNumber){
			spawnEnemies();
			}
		}

	void render() const{
		for(auto& enemy : enemies){
			DrawRectangle(enemy.x, enemy.y, enemy.width, enemy.height, color);
		}
	}

	void reset(){
		enemies.clear();
		std::generate_n(std::back_inserter(enemies), minEnemyNumber, createEnemy);
		
	}

	void spawnEnemies(){
		enemies.push_back(createEnemy());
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
	Vector2 position;
	Rectangle boundingbox;

	void update(float dt){
		for(auto &bullet : bullets){
			bullet.y -= speed * dt;
		}
		//remove bullets that go off the screen
		std::erase_if(bullets, [](const Rectangle& bullet){
			return bullet.y < 0;
					  });
	}

	void render() const{
		for(const auto &bullet : bullets){
			DrawRectangleRec(bullet, color);
		}
	}

	void reset(){
		bullets.clear();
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
	Bullet bullets;

	void update(float dt){
		if(gameState == PLAYING){
			if(IsKeyPressed(KEY_SPACE)){
				Rectangle bullet = {player.position.x + PLAYER_WIDTH / 2 - 5, player.position.y, 10, 20};
				bullets.bullets.push_back(bullet);
				
			}
			
			checkCollision(dt);
			bullets.update(dt);
			stars.update(dt);
			player.update(dt);
			enemy.update(dt);
		}else if(gameState == GAMEOVER){
			stars.update(dt);
			if(IsKeyPressed(KEY_R)){
				gameState = PLAYING;
				reset();
			}else if(IsKeyDown(KEY_ESCAPE)){
				CloseWindow();
			}
		}
		
		/*bullet.update(dt);*/
	}
	void render(){
		BeginDrawing();
		ClearBackground(BACKGROUND_COLOR);
			stars.render();
			player.render();
			bullets.render();
			enemy.render();
			renderUI();
		EndDrawing();
	}

	void renderUI(){
		if(gameState == PLAYING){
			DrawText(TextFormat("Lives: %d", player.maxLives), 10, 10, 20, WHITE);
		}else if(gameState == GAMEOVER){
			DrawText("Press R to Restart", WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 2, 20, WHITE);
			DrawText("Press ESC to quit the game", WINDOW_WIDTH / 2 - 159, (WINDOW_HEIGHT / 2 + 50),20, WHITE);
		}
	}
	
	//check collision between player and enemy
	void checkCollision(float dt){
		for(const auto& enemyRect : enemy.enemies){
			if(CheckCollisionRecs(player.getbounds(), enemyRect)){
				//iftrueremove the enemy that collided with the bullet
				std::erase_if(enemy.enemies, [&](const Rectangle& e){
					return e.x == enemyRect.x && e.y == enemyRect.y;
				});
				player.takeDamage();
				if(player.maxLives <= 0){
					gameState = GAMEOVER;
				}
			}
			//for each bullet check collision with enemy
			for(const auto& bullets : bullets.bullets){
				if(CheckCollisionRecs(bullets, enemyRect)){
				//iftrueremove the enemy that collided with the bullet from the enemy
					std::erase_if(enemy.enemies, [&](const Rectangle& e){
						return e.x == enemyRect.x && e.y == enemyRect.y;
								  });
			}
			}
			
		}
	
	}
			
	void reset(){
		stars.reset();
		player.reset();
		enemy.reset();
		bullets.reset();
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
