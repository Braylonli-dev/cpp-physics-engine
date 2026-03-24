#include <iostream>
#include <vector>


struct Vec2 {
	float x, y;
};


struct Body{
	Vec2 position;
	Vec2 velocity;
	float width, height;
};

	bool checkCollision(const Body& a, const Body& b){
		return (a.position.x < b.position.x + b.width &&
				a.position.x + a.width > b.position.x &&
				a.position.y < b.position.y + b.height &&
				a.position.y + a.height > a.position.y);

	}

	void applyGravity(Body &b, float gravity) {
		b.velocity.y += gravity;
	}


	void update(Body &b) {
		b.position.x += b.velocity.x;
		b.position.y += b.velocity.y;
	}

	void resolveCollision(Body &player, const Body& ground) {
		if (checkCollision(player, ground)) {
			player.position.y = ground.position.y - player.height;
			player.velocity.y = 0;
			std::cout << " Collision detected with ground \n";
		}
	}

	int main(){
		Body player = {{0, 0}, {1, 0}, 2, 2};
		Body ground = {{0, 10}, {0, 0}, 20, 2};

		float gravity = 0.5f;

		for (int i = 0; i < 20; i++){
			applyGravity(player, gravity);
			update(player);
			resolveCollision(player, ground);

			std::cout << "Step " << i
					  << " | Position: (" << player.position.x
					  << " , " << player.position.y << " )\n";
		}
			return 0;
	}