#include <raylib.h>
#include <raymath.h>
#include <iostream> 
#include <vector>
#include <functional>
#include <deque>

using namespace std; 
const int cellsize = 30; 
const int cellcount = 25;
double lastupdate = 0; 
bool eventriggered(double interval) {
	double currentTime = GetTime(); 
	if (currentTime - lastupdate >= interval)
	{
		lastupdate = currentTime; 
		return true;
	}
	return false; 

}
bool elementInDeque(Vector2 element, deque<Vector2> deque) {
	for (unsigned int i = 0; i < deque.size(); i++) {
		if (Vector2Equals(deque[i], element)) {
			return true; 

		}
	}
	return false; 

}
Color green = { 173,204, 96, 255 };
class WindowInit {
public:
	WindowInit(int w = 750 , int h = 750, int fps = 60 , const char* title = "SNAKE") {
		InitWindow(w, h, title); 
		SetTargetFPS(fps);
	}
	~WindowInit() {
		CloseWindow();
		
	}
	WindowInit(const WindowInit&) = delete; 
	WindowInit& operator=(const WindowInit&) = delete;
};
class Draw {
public:
	Draw() {
		BeginDrawing();
	}

	void add(function<void()> drawfuc) {
		q.push_back(drawfuc);
	}
	void Execute() {
		for (const auto& i : q) {
			i(); 
		}
	}

	~Draw() {
		Execute(); 
		EndDrawing();
		q.clear();

	}
private:
	vector<function<void()>> q;

};
class Food {
public:
	Vector2 position;
	Food(deque<Vector2> snakebody) {
		Image img = LoadImage("asset/food.png");
		texture = LoadTextureFromImage(img);
		UnloadImage(img);
		position = GenerateRamdomPos(snakebody);
	}
	void draw() {
		DrawTexture(texture,position.x * cellsize, position.y * cellsize, WHITE);
	}
	Vector2 GenerateRandomCell() {
		float x = GetRandomValue(0, cellcount - 1);
		float y = GetRandomValue(0, cellcount - 1);
		return Vector2{ x , y }; 

	}
	Vector2 GenerateRamdomPos(deque<Vector2>snakeBody) {
		Vector2 position = GenerateRandomCell();
		while (elementInDeque(position, snakeBody)) {
			position = GenerateRandomCell();
		}
		return position; 

	}
	~Food(){
		UnloadTexture(texture);
	}
private:
	
	Texture2D texture; 

};
class Snake{
public: 
	bool addSegment = false;

	Vector2 Direction{ 1,0 };
	deque<Vector2> body = { Vector2{6,9}, Vector2{5,9},Vector2{4,9} };
	void draw() {
		for (int i = 0; i < body.size(); i++) {
			float x = body[i].x; 
			float y = body[i].y;
			Rectangle segment = Rectangle{x * cellsize,y * cellsize, (float)cellsize, (float)cellsize };
			DrawRectangleRounded(segment,0.5,6,DARKGREEN);
		}
	}
	void update() {
		body.push_front(Vector2Add(body[0], Direction));
		if (addSegment == true) {
			
			addSegment = false; 

		}
		else {
			body.pop_back();

		}
		
	}
	void reset() {
		body = { Vector2{6,9},Vector2{5,9},Vector2{4,9} };
		Direction = { 1, 0 };
	}
};

bool running = true; 
int main(void) {
	
	WindowInit window(cellsize *cellcount , cellsize * cellcount,60 );
	Snake snake;
	Food food=Food(snake.body);

	while (!WindowShouldClose()) {
		{
				Draw draw;

				draw.add([]() {
					ClearBackground(green);
					});
				draw.add([&food]() {
					food.draw();
					});
				draw.add([&snake]() {
					snake.draw();
					if (IsKeyPressed(KEY_UP) && snake.Direction.y != 1) {
						snake.Direction = { 0,-1 };
					}
					if (IsKeyPressed(KEY_DOWN) && snake.Direction.y != 1) {
						snake.Direction = { 0,1 };
					}
					if (IsKeyPressed(KEY_LEFT) && snake.Direction.x != 1) {
						snake.Direction = { -1,0 };
					}
					if (IsKeyPressed(KEY_RIGHT) && snake.Direction.x != 1) {
						snake.Direction = { 1,0 };
					}
					if (eventriggered(0.2)) {
						snake.update();
					}
					});
			
				if (Vector2Equals(snake.body[0], food.position)) {
					food.position = food.GenerateRamdomPos(snake.body);
					snake.addSegment = true;

				}
				if (snake.body[0].x == cellcount || snake.body[0].x == -1) {
					cout << "game over " << endl;
					snake.reset();
					food.position = food.GenerateRamdomPos(snake.body);
					running = false;

				}
				if (snake.body[0].y == cellcount || snake.body[0].y == -1) {

					cout << "game over " << endl;
					snake.reset();
					food.position = food.GenerateRamdomPos(snake.body);
					running = false;


				}
			
			
		}
		
	}
	return 0; 
	
}