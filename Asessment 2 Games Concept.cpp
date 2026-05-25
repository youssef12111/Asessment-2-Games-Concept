// Assessment 2 Games Concepts

// Student ID: 21152698
// Full Name: Youssef Hegazi Youssef Elseisi

#include "TL-Engine11.h"
#include <vector>
#include <fstream>
#include <iostream>
#include <future>
#include <sstream>
#include <windows.h>                 // For Windows-specific functions
#pragma comment(lib, "winmm.lib")   // Linking the multimedia library for sound
#include "mmsystem.h"              // For playing sounds




using namespace std;
using namespace tle;


// constants variables
const float CAR_RADIUS = 3.24034f;
const float WALL_WIDTH = 1.868164f;
const float WALL_DEPTH = 2.67118f;
const float ISLE_WIDTH = 2.35058f;
const float ISLE_DEPTH = 3.83496f;
const float CHECKPOINT_WIDTH = 10.5f;
const float CHECKPOINT_DEPTH = 3.5f;
const float NON_PLAYER_CAR_WIDTH = 3.46169f;
const float NON_PLAYER_CAR_DEPTH = 5.92205f;
const float TANK_WIDTH = 2.16169f;
const float TANK_DEPTH = 2.12205f;
const float TRIBUNE3_WIDTH = 46.828f;
const float TRIBUNE3_DEPTH = 33.185f;
const float CHECKPOINT_LEG_WIDTH = 0.16169f;
const float CHECKPOINT_LEG_DEPTH = 0.12205f;
int hoverCarHealth = 100;
const float BOOST_FACTOR = 0.00018f; 
const float ROTATION_ANGLE_90 = 90.0f;

// constant variables for moving the camera
const EKeyCode turnCamLeftKey = Key_Left;
const EKeyCode turnCamRightKey = Key_Right;
const EKeyCode backwardCamKey = Key_Down;
const EKeyCode forwardCamKey = Key_Up;

// constant variables for moving the hover car
const EKeyCode turnCarLeftKey = Key_A;
const EKeyCode turnCarRightKey = Key_D;
const EKeyCode backwardCarKey = Key_S;
const EKeyCode forwardCarKey = Key_W;

// constant variables for gaem controls
const EKeyCode resetKey = Key_1;
const EKeyCode firstPersonCamKey = Key_2;
const EKeyCode boostKey = Key_Space;
const EKeyCode changeSongKey = Key_Return;
const EKeyCode carHornKey = Key_Shift;
const EKeyCode exhuastKey = Key_0;
const EKeyCode restartKey = Key_9;
const EKeyCode exitKey = Key_Escape;
const EKeyCode FlipCameraViewKey = Key_3;

// Constants for thrust, boost, and drag
const float NORMAL_THRUST_FACTOR = 0.0006f;
const float BOOSTED_THRUST_FACTOR = NORMAL_THRUST_FACTOR * 2.0f; // 50% greater
const float NORMAL_DRAG_FACTOR = -0.003f;
const float BOOSTED_DRAG_FACTOR = -0.009f; // Double the normal drag when overheated
const float HOVER_AMPLITUDE = 0.009f; // Amplitude for hover effect
const float LEAN_FACTOR = 0.6f; // How much the car leans into turns
const float LIFT_FACTOR = 0.02f; // How much the car lifts when accelerating
const float HOVER_FREQUENCY_MULTIPLIER = 2.0f;

// Constants for positioning and timing related to boost and cooldown mechanics in the game.
const int BOOST_TIMER_DISPLAY_X = 200;
const int BOOST_TIMER_DISPLAY_Y = 200;
const int COOLDOWN_TIMER_DISPLAY_X = 200;
const int COOLDOWN_TIMER_DISPLAY_Y = 200;
const int BOOST_MESSAGE_X_POS = 10;
const int BOOST_MESSAGE_Y_POS = 500;
const float BOOST_ACTIVE_TIME = 3.0f;
const float BOOST_COOLDOWN_TIME = 5.0f;
const float COOLDOWN_UPDATE_RATE = 6.0f;
const float BOOSTER_TIME_UODATE_RATE = 6.0f;

// constants for restarting the game 
const float ZPos = -25.0f;
const int INITIAL_HOVERCAR_HEALTH = 100;
const int INITIAL_LAP = 1;
const int INITIAL_STAGE = 1;
const bool INITIAL_DISPLAY_TIME = true;
const bool INITIAL_USER_CAN_PLAY = false;
const float INITIAL_COUNTER = 4.0f;
const float INITIAL_RACE_TIME = 0.0f;
const float INITIAL_VECTOR_VALUE = 0.0f;
const float INITIAL_FACING_VECTOR_Y = 1.0f;

// Constants variables for the second nonPlayer car
const float ROTATE_ANGLE_LEFT = -90.0f;
const float Z_MOVEMENT_THRESHOLD_START = 88.0f;
const float X_MOVEMENT_THRESHOLD_LEFT = -90.0f;
const float Z_MOVEMENT_THRESHOLD_RIGHT = 37.0f;
const float X_MOVEMENT_THRESHOLD_Left = -37.0f; 
const float Z_MOVEMENT_THRESHOLD_FORWARD = 75.0f;

// Constant variables for the first nonPlayer car 
const float ROTATION_ANGLE_270 = 270.0f;
const float Z_ROTATE_THRESHOLD = 118.0f;
const float X_ROTATE_FORWARD_THRESHOLD = 147.0f;
const float Z_ROTATE_BACKWARD_THRESHOLD = 90.0f;
const float X_ROTATE_BACKWARD_THRESHOLD = 28.0f;
const float Z_PREPARE_X_MOVEMENT_THRESHOLD = -18.0f;
const int SECOND_LAP = 2;

// Define constants for song numbers
const int SONG_1 = 1;
const int SONG_2 = 2;
const int SONG_3 = 3;
const int SONG_4 = 4;
const int SONG_5 = 5;

// constant variable for bouncing off factor
const float COLLISION_BOUNCE_FACTOR = 0.6f;

// Constant variables for game dialog
const float TEXT_X_OFFSET_RATIO = 2.0f;
const float TEXT_Y_OFFSET = 20.0f;
const float COUNTDOWN_DURATION = 3.0f;
const float FRAME_TIME_RATIO = 0.1f;

// Constant variables for X axis and Z axis positions of the hover car 
const int CAR_Z_POS_DISPLAY_X = 990;
const int CAR_Z_POS_DISPLAY_Y = 620;
const int CAR_X_POS_DISPLAY_X = 990;
const int CAR_X_POS_DISPLAY_Y = 650;

// Definitions for index ranges, rotation angles, and scale factors for game environment elements.
const int SPECIAL_INDEX_START_FOR_WALLS = 21;
const int SPECIAL_INDEX_END_FOR_WALLS = 117;
const int SPECIAL_INDEX_START_FOR_AISLE = 9;
const int SPECIAL_INDEX_FOR_TRIBUNE1 = 2;
const int SPECIAL_INDEX_START_FOR_WALKWAY = 8;
const int SPECIAL_INDEX_END_FOR_WALKWAY = 29;
const int CHECKPOINT_ROTATION_START_INDEX = 0;
const int CHECKPOINT_ROTATION_END_INDEX = 4;
const int SPECIAL_INDEX_FOR_LARGE_WALKWAY = 32;
const int SPECIAL_INDEX_START_FOR_SCALED_WATER_TANK = 7;
const int ROTATED_90_DEGREES = 90;
const int FIRST_TRIBUNE1_SCALE = 2;
const float SECOND_TRIBUNE1_SCALE = 1.5f;
const float WATER_TANK_SCALE = 1.9f;
const float GENERAL_SCALE_1_2 = 1.2f;
const float WALKWAY_SCALE = 3.4f;
const float SMALL_WATER_TANK_SCALE = 0.5f;
const int SEC_NON_PLAYER_HOVER_CAR_SCALE = 2;
const int WALKWAY_FOR_LARGE_SCALE = 2;
const int SECOND_TRIBUNE3_SCALE = 4;

// A 2D vector with components along the X and Z axes.
// Each component is a floating-point number, allowing for fractional values.
struct Vector2D
{
	float x, z;
};


// structure for positions
struct Point
{
	float x, y, z;
};


// Enumuration to categorize different game objects
enum ModelType
{
	CheckPiont,
	Aisle,
	Walls,
	WaterTank,
	Tribune1,
	Ground,
	Skybox,
	Flare,
	Walkway,
	Tribune3,
	Interstellar,
	NonPlayerHoverCar,
	SecNonPlayerHoverCar,
	Cross,
	IsleCorner
};



// Enumuration to manage the current state of the game for the countdown to let the game start
enum GameState
{
	Start,
	Countdown,
	Play,
};





//  Function prototypes for game functionalities
void setPositionsFromTheFile(vector<Point>& checkpoints, vector<Point>& aisles, vector<Point>& walls,
	vector<Point>& waterTanks, vector<Point>& tribune1, vector<Point>& ground,vector<Point>& skybox, 
	vector<Point>& flare, vector<Point>& walkway, vector<Point>& tribune3, vector<Point>& interstellar,
	vector<Point>& nonPlayerHoverCar, vector<Point>& secNonPlayerHoverCar, vector<Point>& cross, Point& hoverCar, Point& camera, vector<Point>& isleCorner);

void controlHoverCar(IModel* hoverCar, TLEngine* myEngine, float thrustForward, float thrustBackward, float turnSpeed,
	vector<IModel*>& wallModels, vector<IModel*>& checkpointModels, Vector2D& momentum, Vector2D& thrust, Vector2D& drag,
	Vector2D& facingVector, float CHECKPOINT_WIDTH, bool& boostAllowed, EKeyCode boostKey, EKeyCode turnCarLeftKey,
	EKeyCode turnCarRightKey, EKeyCode backwardCarKey, EKeyCode forwardCarKey, float& boostTimer,
	float frameTime, float& cooldownTimer, IFont* myFont, float oldXPos, float oldZPos, IFont* font);

void controlHoverCarWithoutBoost(IModel* hoverCar, TLEngine* myEngine, float thrustForward, float thrustBackward, float turnSpeed,
	vector<IModel*>& wallModels, vector<IModel*>& checkpointModels, Vector2D& momentum, Vector2D& thrust, Vector2D& drag,
	Vector2D& facingVector, float CHECKPOINT_WIDTH, EKeyCode turnCarLeftKey, EKeyCode turnCarRightKey, EKeyCode backwardCarKey, 
	EKeyCode forwardCarKey, float frameTime, IFont* myFont, float oldXPos, float oldZPos, IFont* font);

void cameraMovement(EKeyCode turnLeftKey, EKeyCode turnRightKey, EKeyCode forwardKey, EKeyCode backwardKey, TLEngine* myEngine, ICamera* myCamera, float CAMERA_MOVEMENT_SPEED);

void positionCamera(ICamera* camera, IModel* hoverCar, float height, float distance);

void loadGameDialog(GameState& type, IFont* myFont, ISprite* ui_backdropSprite, float& counter, float frameTime, TLEngine* myEngine, bool& userCanPlay);

vector <IModel*> CreateModels(IMesh* mesh, const vector<Point>& positions, ModelType type);

Vector2D scalar(float scaleFactor, Vector2D originalVector);

Vector2D addThree(Vector2D vector1, Vector2D vector2, Vector2D vector3);

bool sphereToBoxCollesion(IModel* sphere, IModel* box, float boxWidth, float boxDepth, float sphereRadius);

void movent2DCollission(IModel* hoverCar, Vector2D& momentum, Vector2D& thrust, Vector2D& drag, Vector2D& facingVector);

void displaySpeed(TLEngine* myEngine, IFont* myFont, const Vector2D& momentum);

void displayHealth(TLEngine* myEngine, IFont* myFont, int hoverCarHealth);

void song1();
void song2();
void song3();
void song4();
void song5();
void PlayMusic(int currentSong);
void carHornSound();
void exhaustSound();

void MoveNonPlayerCar(IModel* nonPlayerCar, float speed, float frameTime,
	bool& hasRotated, bool& hasRotatedBack,
	bool& hasRotatedAt90, bool& hasRotatedAt28,
	bool& hasRotatedAtMinus18, bool& hasRotatedAtZero,
	int& lapCount, bool& isRaceFinished);

void moveSecondNPC(IModel* secondNPC, float nPCSpeed, float frameTime, bool& Rotated, bool& rotatedBack, bool& movedNegZ, bool& movedPosX, bool& movedPosZ);




void InitializeGame(TLEngine* myEngine, IModel*& hoverCar, vector<IModel*>& checkpointModels, int& hoverCarHealth,
	int& currentSong, GameState& currentState, float& currentCounter, Vector2D& momentum, Vector2D& thrust, Vector2D& drag,
	Vector2D& facingVector, int& currentLap, int& currentStage, bool& displayTime, bool& userCanPlay, float& raceTime) 
{
	// Reset player position, health, and other game states
	hoverCar->SetPosition(0, 0, ZPos);
	hoverCar->ResetOrientation();

	hoverCarHealth = INITIAL_HOVERCAR_HEALTH; // Reset health
	currentLap = INITIAL_LAP; // Start from first lap
	currentStage = INITIAL_STAGE; // Start from first stage
	displayTime = INITIAL_DISPLAY_TIME; // Enable time display
	userCanPlay = INITIAL_USER_CAN_PLAY; // Wait for game start
	currentState = Start; // Set game state to start
	currentCounter = INITIAL_COUNTER; // Reset countdown timer
	raceTime = INITIAL_RACE_TIME; // Reset race time

	// Reset movement variables
	momentum = { 0.0f, 0.0f };
	thrust = { 0.0f, 0.0f };
	drag = { 0.0f, 0.0f };
	facingVector = { 0.0f, INITIAL_FACING_VECTOR_Y };
}






void moveSecondNPC(IModel* secondNPC, float nPCSpeed, float frameTime, bool& Rotated, bool& rotatedBack, bool& movedNegZ, bool& movedPosX, bool& movedPosZ) 
{

	// Reset flags to start the cycle over if all movement phases are completed
	if (Rotated && rotatedBack && movedNegZ && movedPosX && movedPosZ) 
	{
		Rotated = false;
		rotatedBack = false;
		movedNegZ = false;
		movedPosX = false;
		movedPosZ = false;
	}

	if (!Rotated)
	{
		float newZ = secondNPC->GetZ() + nPCSpeed * frameTime;
		if (newZ >= Z_MOVEMENT_THRESHOLD_START)
		{
			secondNPC->RotateY(ROTATE_ANGLE_LEFT); // Rotate to move left
			Rotated = true;
		}
		secondNPC->SetZ(newZ);
	}
	else if (!rotatedBack) 
	{
		float newX = secondNPC->GetX() - nPCSpeed * frameTime;
		if (newX <= X_MOVEMENT_THRESHOLD_LEFT)
		{
			secondNPC->RotateY(X_MOVEMENT_THRESHOLD_LEFT); // Rotate to move backward
			rotatedBack = true;
		}
		secondNPC->SetX(newX);
	}
	else if (!movedNegZ)
	{
		float newZ = secondNPC->GetZ() - nPCSpeed * frameTime;
		if (newZ <= Z_MOVEMENT_THRESHOLD_RIGHT)
		{
			secondNPC->RotateY(X_MOVEMENT_THRESHOLD_LEFT); // Rotate to move right
			movedNegZ = true;
		}
		secondNPC->SetZ(newZ);
	}
	else if (!movedPosX) 
	{
		float newX = secondNPC->GetX() + nPCSpeed * frameTime;
		if (newX >= X_MOVEMENT_THRESHOLD_Left)
		{ 
			secondNPC->RotateY(X_MOVEMENT_THRESHOLD_LEFT); // Rotate to move forward
			movedPosX = true;
		}
		secondNPC->SetX(newX);
	}
	else if (!movedPosZ) 
	{
		float newZ = secondNPC->GetZ() + nPCSpeed * frameTime;
		if (newZ >= Z_MOVEMENT_THRESHOLD_FORWARD)
		{ 
			movedPosZ = true;
		}
		secondNPC->SetZ(newZ);
	}
}






// Function to move the non-player hover car along the Z-axis
void MoveNonPlayerCar(IModel* nonPlayerCar, float speed, float frameTime,
	bool& hasRotated, bool& hasRotatedBack,
	bool& hasRotatedAt90, bool& hasRotatedAt28,
	bool& hasRotatedAtMinus18, bool& hasRotatedAtZero,
	int& lapCount, bool& isRaceFinished)
{
	if (isRaceFinished) return; // Early exit if the race is finished

	// Initial movement along the Z axis
	if (!hasRotated)
	{
		float newZ = nonPlayerCar->GetZ() + speed * frameTime;

		if (newZ >= Z_ROTATE_THRESHOLD && !hasRotated)
		{
			nonPlayerCar->RotateY(ROTATION_ANGLE_90); // Rotate the car by 90 degrees
			hasRotated = true;
		}

		nonPlayerCar->SetZ(newZ); // Update the car's Z position
	}
	else if (!hasRotatedBack)
	{
		float newX = nonPlayerCar->GetX() + speed * frameTime;

		if (newX >= X_ROTATE_FORWARD_THRESHOLD && !hasRotatedBack)
		{
			nonPlayerCar->RotateY(ROTATION_ANGLE_90); // Correct comment to 90 degrees for the first X-axis rotation
			hasRotatedBack = true;
		}

		nonPlayerCar->SetX(newX); // Update the car's X position
	}
	else if (!hasRotatedAt90)
	{
		float newZ = nonPlayerCar->GetZ() - speed * frameTime;

		if (newZ <= Z_ROTATE_BACKWARD_THRESHOLD && !hasRotatedAt90)
		{
			nonPlayerCar->RotateY(ROTATION_ANGLE_90); // Rotate by 90 degrees for the first Z-axis backward movement
			hasRotatedAt90 = true;
		}

		nonPlayerCar->SetZ(newZ); // Update the car's Z position
	}
	else if (!hasRotatedAt28)
	{
		float newX = nonPlayerCar->GetX() - speed * frameTime;

		if (newX <= X_ROTATE_BACKWARD_THRESHOLD && !hasRotatedAt28)
		{
			nonPlayerCar->RotateY(ROTATION_ANGLE_270); // Rotate by 270 degrees for the second X-axis backward movement
			hasRotatedAt28 = true;
		}

		nonPlayerCar->SetX(newX); // Keep updating the car's X position until rotation
	}
	else if (!hasRotatedAtMinus18)
	{
		float newZ = nonPlayerCar->GetZ() - speed * frameTime;

		if (newZ <= Z_PREPARE_X_MOVEMENT_THRESHOLD && !hasRotatedAtMinus18)
		{
			nonPlayerCar->RotateY(ROTATION_ANGLE_90); // Rotate by 90 degrees to move along the X-axis backward
			hasRotatedAtMinus18 = true;
		}

		if (!hasRotatedAtMinus18)
			nonPlayerCar->SetZ(newZ); // Update Z position only if the rotation has not happened yet
	}
	else if (!hasRotatedAtZero)
	{
		float newX = nonPlayerCar->GetX() - speed * frameTime;

		if (newX <= 0 && !hasRotatedAtZero)
		{
			nonPlayerCar->RotateY(ROTATION_ANGLE_90); // Rotate by 90 degrees to start moving along the Z axis
			hasRotatedAtZero = true;
		}

		if (!hasRotatedAtZero)
			nonPlayerCar->SetX(newX); // Only update X position if we haven't rotated yet
	}
	else
	{
		// After rotation at X == 0, move along the Z axis
		float newZ = nonPlayerCar->GetZ() + speed * frameTime;

		nonPlayerCar->SetZ(newZ); // Update the car's Z position

		// Check for lap completion and reset for a new lap
		if (newZ >= 0 && hasRotatedAtZero)
		{
			lapCount++; // Increment lap count

			// Reset all rotation flags to begin the sequence anew for the next lap
			hasRotated = false;
			hasRotatedBack = false;
			hasRotatedAt90 = false;
			hasRotatedAt28 = false;
			hasRotatedAtMinus18 = false;
			hasRotatedAtZero = false;

			// Check for the second lap condition to stop the car at Z=2
			if (lapCount == SECOND_LAP && newZ >= 0)
			{
				isRaceFinished = true; // Indicate the race is finished
				return; // Stop moving the car
			}
		}
	}
}







// Display the health of the hover car
void displayHealth(TLEngine* myEngine, IFont* myFont, int hoverCarHealth)
{
	// Define constants for health
	const int HEALTH_LIMIT = 30;
	const int DISPLAY_X = 10; // X position for health display
	const int DISPLAY_Y_OFFSET = myEngine->GetHeight() - 120; // Y offset from the bottom of the screen

	stringstream ss;
	ss << "Health: " << hoverCarHealth;
	if (hoverCarHealth > HEALTH_LIMIT)
	{
		myFont->Draw(ss.str(), DISPLAY_X, DISPLAY_Y_OFFSET, kGreen);
	}
	else if (hoverCarHealth <= HEALTH_LIMIT)
	{
		myFont->Draw(ss.str(), DISPLAY_X, DISPLAY_Y_OFFSET, kRed);
	}
}




// Display the speed of the hover car in km/h
void displaySpeed(TLEngine* myEngine, IFont* myFont, const Vector2D& momentum)
{
	//  1 unit = 1 meter, and converting units/frame to m/s (assuming 60 frames per second)
	// Then converting m/s to km/h by multiplying by 3.6
	float speedInMetersPerSecond = sqrt(momentum.x * momentum.x + momentum.z * momentum.z) * 60;
	float speedInKmH = speedInMetersPerSecond * 3.6;

	// Format the speed to display as an integer
	stringstream ss;
	ss << "Car Speed: " << static_cast<int>(speedInKmH) << " km/h";


	int yPos = 50;
	myFont->Draw(ss.str(), 0, yPos, kBlack);
}



// Play song 1
void song1()
{
	PlaySound(TEXT("song1.wav"), NULL, SND_ASYNC);
	
}

// Play song 2
void song2()
{
	PlaySound(TEXT("song2.wav"), NULL, SND_ASYNC);

}

// Play song 3
void song3()
{
	PlaySound(TEXT("song3.wav"), NULL, SND_ASYNC);

}

// Play song 4
void song4()
{
	PlaySound(TEXT("song4.wav"), NULL, SND_ASYNC);

}

// Play song 5
void song5()
{
	PlaySound(TEXT("song5.wav"), NULL, SND_ASYNC);

}

// play exhaust sound
void exhaustSound()
{
	PlaySound(TEXT("exhaustSound.wav"), NULL, SND_ASYNC);
}

// play car horn sound
void carHornSound()
{
		PlaySound(TEXT("carHorn.wav"), NULL, SND_ASYNC);	
}


// Function to play the music based on the current song state
void PlayMusic(int currentSong) 
{

		switch (currentSong)
		{
		case SONG_1:
			song1();
			break;
		case SONG_2:
			song2();
			break;
		case SONG_3:
			song3();
			break;
		case SONG_4:
			song4();
			break;
		case SONG_5:
			song5();
			break;
		default:
			// If currentSong is not recognized, default to SONG_1
			currentSong = SONG_1;
			song1();
			break;
		}
}


// Simulates 2D collision by inverting and reducing hover car's momentum and plays collision sound effect.
void movent2DCollission(IModel* hoverCar, Vector2D& momentum, Vector2D& thrust, Vector2D& drag, Vector2D& facingVector)
{
	// Invert and scale the momentum's x and z components to simulate bounce effect.
	momentum.x = -momentum.x * COLLISION_BOUNCE_FACTOR;
	momentum.z = -momentum.z * COLLISION_BOUNCE_FACTOR;

	
	hoverCar->Move(momentum.x, 0.0f, momentum.z);
	PlaySound(TEXT("collisionEffect.wav"), NULL, SND_ASYNC);
}



bool sphereToBoxCollesion(IModel* sphere, IModel* box, float boxWidth, float boxDepth, float sphereRadius)
{
	float minX = box->GetX() - (boxWidth / 2.0) - sphereRadius;
	float maxX = box->GetX() + (boxWidth / 2.0) + sphereRadius;

	float minZ = box->GetZ() - (boxDepth / 2.0) - sphereRadius;
	float maxZ = box->GetZ() + (boxDepth / 2.0) + sphereRadius;

	return (sphere->GetX() > minX && sphere->GetX() < maxX && sphere->GetZ() > minZ && sphere->GetZ() < maxZ);
}



Vector2D scalar(float scaleFactor, Vector2D originalVector)
{
	return { scaleFactor * originalVector.x, scaleFactor * originalVector.z };
}

// Adds three 2D vectors together and returns the result
Vector2D addThree(Vector2D vector1, Vector2D vector2, Vector2D vector3)
{
	float sumX = vector1.x + vector2.x + vector3.x;
	float sumZ = vector1.z + vector2.z + vector3.z;

	return { sumX, sumZ };
}


void loadGameDialog(GameState& type, IFont* myFont, ISprite* ui_backdropSprite, float& counter, float frameTime, TLEngine* myEngine, bool& userCanPlay)
{
	if (type == Start)
	{
		myFont->Draw("Hit 'Space' to start", ui_backdropSprite->GetX() + (ui_backdropSprite->GetX() / TEXT_X_OFFSET_RATIO), TEXT_Y_OFFSET);

		if (myEngine->KeyHit(Key_Space))    type = Countdown;
	}
	else if (type == Countdown)
	{
		float adjustedFrameTime = frameTime * FRAME_TIME_RATIO;
		counter -= adjustedFrameTime;

		if (counter > COUNTDOWN_DURATION)                             myFont->Draw("3", ui_backdropSprite->GetX() + (ui_backdropSprite->GetX()), TEXT_Y_OFFSET);
		else if (counter > COUNTDOWN_DURATION - 1)                    myFont->Draw("2", ui_backdropSprite->GetX() + (ui_backdropSprite->GetX()), TEXT_Y_OFFSET);
		else if (counter > COUNTDOWN_DURATION - 2)                    myFont->Draw("1", ui_backdropSprite->GetX() + (ui_backdropSprite->GetX()), TEXT_Y_OFFSET);
		else if (counter > COUNTDOWN_DURATION - 3)
		{
			myFont->Draw("Go!", ui_backdropSprite->GetX() + (ui_backdropSprite->GetX()), TEXT_Y_OFFSET);
			myFont->Draw(" ", ui_backdropSprite->GetX() + (ui_backdropSprite->GetX()), TEXT_Y_OFFSET);
		}
		else
		{
			type = Play;
			counter = 0.0f; // Reset the counter for the next countdown
		}
	}
	else if (type == Play)
	{

		userCanPlay = true;
	}

}




void controlHoverCarWithoutBoost(IModel* hoverCar, TLEngine* myEngine, float thrustForward, float thrustBackward, float turnSpeed,
	vector<IModel*>& wallModels, vector<IModel*>& checkpointModels, Vector2D& momentum, Vector2D& thrust, Vector2D& drag,
	Vector2D& facingVector, float CHECKPOINT_WIDTH, EKeyCode turnCarLeftKey,EKeyCode turnCarRightKey, EKeyCode backwardCarKey,
	EKeyCode forwardCarKey, float frameTime, IFont* myFont, float oldXPos, float oldZPos, IFont* font)
{
	font->Draw("Car X Pos " + to_string(oldXPos), CAR_X_POS_DISPLAY_X, CAR_X_POS_DISPLAY_Y, kBlack);
	font->Draw("Car Z Pos " + to_string(oldZPos), CAR_Z_POS_DISPLAY_X, CAR_Z_POS_DISPLAY_Y, kDarkGrey);


	static float hoverTime = 0;
	hoverTime += frameTime;
	float hoverHeight = sin(hoverTime * HOVER_FREQUENCY_MULTIPLIER) * HOVER_AMPLITUDE; // Oscillate height with a sine wave

	// Apply hover effect to car's vertical position
	hoverCar->MoveLocalY(hoverHeight);

	// Handle turning with lean
	float turnDirection = 0;
	if (myEngine->KeyHeld(turnCarRightKey))
	{
		turnDirection = 1;
	}
	else if (myEngine->KeyHeld(turnCarLeftKey))
	{
		turnDirection = -1;
	}
	hoverCar->RotateLocalZ(turnDirection * LEAN_FACTOR * frameTime); // Lean into turns


	// Handle acceleration with lift
	if (myEngine->KeyHeld(forwardCarKey) || myEngine->KeyHeld(backwardCarKey))
	{
		float accelerationDirection = myEngine->KeyHeld(forwardCarKey) ? 1 : -1;
		hoverCar->RotateLocalX(accelerationDirection * LIFT_FACTOR * frameTime); // Lift front or rear on acceleration
	}



	// Retrieve the current facing vector of the hover car
	float matrix[4][4];
	hoverCar->GetMatrix(&matrix[0][0]);
	facingVector = { matrix[2][0], matrix[2][2] };

	// Reset thrust to ensure it's recalculated each frame
	thrust = { 0.0f, 0.0f };

	// Apply thrust based on player input and whether boosting is allowed
	if (myEngine->KeyHeld(forwardCarKey))
	{
			thrust = scalar(NORMAL_THRUST_FACTOR, facingVector); // Normal thrust	
	}
	else if (myEngine->KeyHeld(backwardCarKey))
	{
		// Reverse thrust; assuming no boost in reverse for simplicity
		thrust = scalar(-NORMAL_THRUST_FACTOR, facingVector);
	}

	// Calculate drag from old momentum
	drag = scalar(NORMAL_DRAG_FACTOR, momentum);

	// Calculate new momentum from old momentum, drag, and thrust
	momentum = addThree(momentum, drag, thrust);

	// Move hover car based on updated momentum
	hoverCar->Move(momentum.x, 0.0f, momentum.z);

	// Handling turning
	if (myEngine->KeyHeld(turnCarRightKey))
	{
		hoverCar->RotateLocalY(turnSpeed); // Turn right
	}
	else if (myEngine->KeyHeld(turnCarLeftKey))
	{
		hoverCar->RotateLocalY(-turnSpeed); // Turn left
	}
}






void controlHoverCar(IModel* hoverCar, TLEngine* myEngine, float thrustForward, float thrustBackward, float turnSpeed,
	vector<IModel*>& wallModels, vector<IModel*>& checkpointModels, Vector2D& momentum, Vector2D& thrust, Vector2D& drag,
	Vector2D& facingVector, float CHECKPOINT_WIDTH, bool& boostAllowed, EKeyCode boostKey, EKeyCode turnCarLeftKey,
	EKeyCode turnCarRightKey, EKeyCode backwardCarKey, EKeyCode forwardCarKey, float& boostTimer,
	float frameTime, float& cooldownTimer, IFont* myFont, float oldXPos, float oldZPos, IFont* font)
{

	font->Draw( "Car X Pos " + to_string(oldXPos), CAR_X_POS_DISPLAY_X, CAR_X_POS_DISPLAY_Y, kBlack);
	font->Draw("Car Z Pos " + to_string(oldZPos), CAR_Z_POS_DISPLAY_X, CAR_Z_POS_DISPLAY_Y, kDarkGrey);

	static float hoverTime = 0;
	hoverTime += frameTime;
	float hoverHeight = sin(hoverTime * HOVER_FREQUENCY_MULTIPLIER) * HOVER_AMPLITUDE; // Oscillate height with a sine wave

	// Apply hover effect to car's vertical position
	hoverCar->MoveLocalY(hoverHeight);

	// Handle turning with lean
	float turnDirection = 0;
	if (myEngine->KeyHeld(turnCarRightKey)) 
	{
		turnDirection = 1;
	}
	else if (myEngine->KeyHeld(turnCarLeftKey)) 
	{
		turnDirection = -1;
	}
	
	hoverCar->RotateLocalZ(turnDirection * LEAN_FACTOR * frameTime); // Lean into turns


	// Handle acceleration with lift
	if (myEngine->KeyHeld(forwardCarKey) || myEngine->KeyHeld(backwardCarKey)) 
	{
		float accelerationDirection = myEngine->KeyHeld(forwardCarKey) ? 1 : -1;
		hoverCar->RotateLocalX(accelerationDirection *  LIFT_FACTOR  * frameTime); // Lift front or rear on acceleration
	}

	// Retrieve the current facing vector of the hover car
	float matrix[4][4];
	hoverCar->GetMatrix(&matrix[0][0]);
	facingVector = { matrix[2][0], matrix[2][2] };

	// Reset thrust to ensure it's recalculated each frame
	thrust = { 0.0f, 0.0f };

	
	string boostMessage = "";
	boostMessage = "Boost Active";


	// Boosting logic
	if (boostAllowed && myEngine->KeyHeld(boostKey) && myEngine->KeyHeld(forwardCarKey)) 
	{
		boostTimer += frameTime / BOOSTER_TIME_UODATE_RATE;
		if (boostTimer <= BOOST_ACTIVE_TIME)
		{ // Boost is active and not overheated
			thrust = scalar(BOOSTED_THRUST_FACTOR, facingVector);
			hoverCar->SetSkin("Fire.jpg");
			myFont->Draw("boost Timer: " +to_string(boostTimer), BOOST_TIMER_DISPLAY_X, BOOST_TIMER_DISPLAY_Y, kBlack);
		}
		else 
		{ // Boost overheats
			drag = scalar(BOOSTED_DRAG_FACTOR, momentum); // Increase drag due to overheating
			boostAllowed = false;
			cooldownTimer = BOOST_COOLDOWN_TIME; // Start cooldown
		}
	}
	else 
	{ // Not boosting or boost is not allowed
		if (myEngine->KeyHeld(forwardCarKey)) 
		{
			thrust = scalar(NORMAL_THRUST_FACTOR, facingVector);
		}
		else if (myEngine->KeyHeld(backwardCarKey)) 
		{
			thrust = scalar(-NORMAL_THRUST_FACTOR, facingVector); // Normal reverse thrust
		}
		hoverCar->SetSkin("sp02-01.jpg");
	}

	// Cooldown logic
	if (!boostAllowed)
	{
		cooldownTimer -= frameTime / COOLDOWN_UPDATE_RATE;
		myFont->Draw("Cool Down Timer: " + to_string(cooldownTimer), COOLDOWN_TIMER_DISPLAY_X, COOLDOWN_TIMER_DISPLAY_Y, kGreen);
		boostMessage = "Boost not Active";
		if (cooldownTimer <= 0) 
		{
			boostAllowed = true; // Re-enable boost
			boostTimer = 0; // Reset boost timer
		}
	}

	// Calculate drag from old momentum
	drag = scalar(NORMAL_DRAG_FACTOR, momentum);

	// Calculate new momentum from old momentum, drag, and thrust
	momentum = addThree(momentum, drag, thrust);

	// Move hover car based on updated momentum
	hoverCar->Move(momentum.x, 0.0f, momentum.z);

	// Handling turning
	if (myEngine->KeyHeld(turnCarRightKey)) 
	{
		hoverCar->RotateLocalY(turnSpeed); // Turn right
	}
	else if (myEngine->KeyHeld(turnCarLeftKey)) 
	{
		hoverCar->RotateLocalY(-turnSpeed); // Turn left
	}
	myFont->Draw(boostMessage, BOOST_MESSAGE_X_POS, BOOST_MESSAGE_Y_POS, kCyan);
}




// Function to position the camera above and behind the hover car
void positionCamera(ICamera* camera, IModel* hoverCar, float height, float distance)
{
	float carX = hoverCar->GetX();
	float carY = hoverCar->GetY();
	float carZ = hoverCar->GetZ();

	// Calculate camera position based on car's position and offsets
	float cameraX = carX;
	float cameraY = carY + height;
	float cameraZ = carZ + distance;

	// Set camera's position
	camera->SetPosition(cameraX, cameraY, cameraZ);
}



// Function to handle camera movement based on key inputs
void cameraMovement(EKeyCode turnLeftKey, EKeyCode turnRightKey, EKeyCode forwardKey, EKeyCode backwardKey, TLEngine* myEngine, ICamera* myCamera, float CAMERA_MOVEMENT_SPEED)
{
	if (myEngine->KeyHeld(turnRightKey))
	{
		myCamera->MoveX(CAMERA_MOVEMENT_SPEED);
	}
	else if (myEngine->KeyHeld(turnLeftKey))
	{
		myCamera->MoveX(-CAMERA_MOVEMENT_SPEED);
	}
	else if (myEngine->KeyHeld(forwardKey))
	{
		myCamera->MoveZ(CAMERA_MOVEMENT_SPEED);
	}
	else if (myEngine->KeyHeld(backwardKey))
	{
		myCamera->MoveZ(-CAMERA_MOVEMENT_SPEED);
	}
}




// Function to create models for a given set of positions
vector <IModel*> CreateModels(IMesh* mesh, const vector<Point>& positions, ModelType type)
{

	vector<IModel*> modelsVector;
	for (int i = 0; i < positions.size(); i++)
	{
		const auto& pos = positions.at(i);
		IModel* model = mesh->CreateModel(pos.x, pos.y, pos.z);
		modelsVector.push_back(model);
		if (type == Walls && i > SPECIAL_INDEX_START_FOR_WALLS && i < SPECIAL_INDEX_END_FOR_WALLS)
		{
			model->RotateY(ROTATED_90_DEGREES);
		}
		else if (type == Aisle && i >= SPECIAL_INDEX_START_FOR_AISLE)
		{
			model->RotateY(ROTATED_90_DEGREES);
			model->SetSkin("poolwood2.jpg");
		}
		else if (type == CheckPiont && i > CHECKPOINT_ROTATION_START_INDEX && i < CHECKPOINT_ROTATION_END_INDEX)
		{
			model->RotateY(ROTATED_90_DEGREES);
			model->SetSkin("blackball.jpg");
		}
		else if (type == Tribune1 && i == SPECIAL_INDEX_FOR_TRIBUNE1)
		{
			model->Scale(FIRST_TRIBUNE1_SCALE);
			model->SetSkin("cuemetal.jpg");
		}
		else if (type == Tribune1)
		{
			model->Scale(SECOND_TRIBUNE1_SCALE);
			model->SetSkin("clouds.jpg");
		}
		else if (type == WaterTank)
		{
			model->Scale(WATER_TANK_SCALE);
		}
		else if (type == Walls)
		{
			model->Scale(GENERAL_SCALE_1_2);
		}
		else if (type == Aisle)
		{
			model->Scale(GENERAL_SCALE_1_2);
			model->SetSkin("poolwood2.jpg");
		}
		else if (type == CheckPiont)
		{
			model->Scale(GENERAL_SCALE_1_2);
			model->SetSkin("blackball.jpg");
		}
		else if (type == Walkway)
		{
			model->Scale(WALKWAY_SCALE);
			model->SetSkin("sorbogon.jpg");
		}
		if (type == CheckPiont && i == 3)
		{
			model->ScaleX(1.5);
			model->SetSkin("blackball.jpg");
		}
		if (type == CheckPiont && i == 4)
		{
			model->ScaleY(1.5);
			model->SetSkin("blackball.jpg");
		}
		if (type == Walkway && i > SPECIAL_INDEX_START_FOR_WALKWAY && i < SPECIAL_INDEX_END_FOR_WALKWAY)
		{
			model->RotateY(ROTATED_90_DEGREES);
		}
		if (type == WaterTank && i > SPECIAL_INDEX_START_FOR_SCALED_WATER_TANK)
		{
			model->Scale(SMALL_WATER_TANK_SCALE);
		}
		if (type == Interstellar)
		{
			model->RotateY(ROTATED_90_DEGREES);
			model->SetSkin("sorbogon.jpg");
			model->Scale(0.4);
		}
		if (type == Interstellar && i == 1)
		{
			model->SetSkin("earthplain.jpg");
		}
		if (type == Interstellar && i == 2)
		{
			model->SetSkin("pluto.jpg");
		}
		if (type == Ground)
		{
			model->SetSkin("grass1.jpg");
		}
		if (type == Skybox)
		{
			model->SetSkin("sky5.jpg");
		}
		if (type == NonPlayerHoverCar)
		{
			model->SetSkin("td_interstellar.jpg");
		}
		if (type == SecNonPlayerHoverCar)
		{
			model->SetSkin("tiles_bright.jpg");
			model->Scale(SEC_NON_PLAYER_HOVER_CAR_SCALE);
		}
		if (type == WaterTank && i == 11)
		{
			model->RotateY(-ROTATION_ANGLE_90);
		}
		if (type == Cross && i > 0 && i < 4)
		{
			model->RotateY(ROTATION_ANGLE_90);
		}
		if (type == Cross)
		{
			model->Scale(0.5);
		}
		if (type == Tribune3)
	    {
			model->Scale(SECOND_TRIBUNE3_SCALE);
			model->SetSkin("brick1.jpg");
		}
		if (type == IsleCorner)
	    {
			model->Scale(0.2);
			model->SetSkin("blackball.jpg");
		}
		if (type == WaterTank && i == 0)
	    {
			model->Scale(0.5);
			model->RotateZ(ROTATION_ANGLE_90);
			model->RotateX(ROTATION_ANGLE_90);
			model->RotateY(-45);
		}
		if (type == WaterTank && i == 1)
	    {
			model->Scale(0.6);
		}
	}

	return modelsVector;
}


// Initialize game state, loading positions for game objects from a file.
void setPositionsFromTheFile(vector<Point>& checkpoints, vector<Point>& aisles, vector<Point>& walls,
	vector<Point>& waterTanks, vector<Point>& tribune1, vector<Point>& ground,
	vector<Point>& skybox, vector<Point>& flare, vector<Point>& walkway, vector<Point>& tribune3, vector<Point>& interstellar,
	vector<Point>& nonPlayerHoverCar, vector<Point>& secNonPlayerHoverCar, vector<Point>& cross, Point& hoverCar, Point& camera, vector<Point>& isleCorner)
{
	// Open the file for reading
	ifstream infile("Data.txt");

	// Check if the file is open
	if (!infile.is_open())
	{
		cerr << "Failed to open the file." << endl;
		return;
	}

	// Variables to store data read from the file
	string type;
	float x, y, z;

	// Read data from the file until the end
	while (infile >> type >> x >> y >> z)
	{

		if (type == "checkpoint")
		{

			checkpoints.push_back({ x, y, z });
		}
		else if (type == "isle")
		{

			aisles.push_back({ x, y, z });
		}
		else if (type == "wall")
		{

			walls.push_back({ x, y, z });
		}
		else if (type == "waterTanks")
		{

			waterTanks.push_back({ x, y, z });
		}
		else if (type == "tribune1")
		{
			tribune1.push_back({ x, y, z });
		}
		else if (type == "ground")
		{
			ground.push_back({ x, y, z });
		}
		else if (type == "skybox")
		{
			skybox.push_back({ x, y, z });
		}
		else if (type == "flare")
		{
			flare.push_back({ x, y, z });
		}
		else if (type == "walkway")
		{
			walkway.push_back({ x, y, z });
		}
		else if (type == "tribune3")
		{
			tribune3.push_back({ x, y, z });
		}
		else if (type == "interstellar")
		{
			interstellar.push_back({ x, y, z });
		}
		else if (type == "nonPlayerHoverCar")
		{
			nonPlayerHoverCar.push_back({ x, y, z });
		}
		else if (type == "secNonPlayerHoverCar")
		{
			secNonPlayerHoverCar.push_back({ x, y, z });
		}
		else if (type == "cross")
		{
			cross.push_back({ x, y, z });
		}
		else if (type == "hoverCar")
		{
			hoverCar = { x, y, z };
		}
		else if (type == "camera")
		{
			camera = { x, y, z };
		}
		else if (type == "isleCorner")
		{
			isleCorner.push_back({ x, y, z });
		}
		
	}

	// Close the file after reading
	infile.close();
}


int main()
{
	// Create a 3D engine (using TL11 engine here) and open a window for it
	
	TLEngine* myEngine = New3DEngine(kTLX);
	myEngine->StartWindowed();

	// Add default folder for meshes and other media
	myEngine->AddMediaFolder("C:\\Game conceptsData\\TL-Engine11\\Media");
	myEngine->AddMediaFolder("Media");

	/**** Set up your scene here ****/

	const float FRAME_TIME = myEngine->FrameTime();
	

	// boolean to track if the player pressed space to commence the game once he sees 'Go!'
	bool userCanPlay = false;

	// Define vectors to hold positions for different models
	vector<Point> checkpoints, aisles, walls, waterTanks, tribune1, ground, skybox, flare,
		          walkway, tribune3, interstellar, nonPlayerHoverCar, secNonplayerHoverCar, cross, isleCorner;

	Point hoverCarPosition;
	Point cameraPositions;


	// Read points from file and set positions for various models
	setPositionsFromTheFile(checkpoints, aisles, walls, waterTanks, tribune1, ground, skybox, flare, walkway, tribune3, interstellar,
		                    nonPlayerHoverCar, secNonplayerHoverCar, cross, hoverCarPosition, cameraPositions, isleCorner);


	// Camera initial position from file
	ICamera* myCamera = myEngine->CreateCamera(kManual, cameraPositions.x, cameraPositions.y, cameraPositions.z);

	// constant variables
	const float MOUSE_SENSITIVITY = 8.0f * FRAME_TIME;
	const float CAMERA_MOVEMENT_SPEED = 8.0f * FRAME_TIME;
	const float CAMERA_HEIGHT = 10.0f;     // height above the car
	const float CAMERA_DISTANCE = -10.0f; // distance behind the car


	// Load mesh files for models
	IMesh* checkpointMesh = myEngine->LoadMesh("checkpoint.x");
	IMesh* aisleMesh = myEngine->LoadMesh("IsleStraight.x");
	IMesh* wallMesh = myEngine->LoadMesh("Wall.x");
	IMesh* waterTankMesh = myEngine->LoadMesh("TankSmall1.x");
	IMesh* crossMesh = myEngine->LoadMesh("cross.x");
	IMesh* tribune1Mesh = myEngine->LoadMesh("tribune1.x");
	IMesh* groundMesh = myEngine->LoadMesh("ground.x");
	IMesh* skyBoxMesh = myEngine->LoadMesh("skybox 07.x");
	IMesh* flareMesh = myEngine->LoadMesh("flare.x");
	IMesh* walkwayMesh = myEngine->LoadMesh("Walkway.x");
	IMesh* tribune3Mesh = myEngine->LoadMesh("tribune3.x");
	IMesh* interstellarMesh = myEngine->LoadMesh("interstellar.x");
	IMesh* nonplayerHoverCarMesh = myEngine->LoadMesh("race2.x");
	IMesh* secNonplayerHoverCarMesh = myEngine->LoadMesh("race2.x");

	IMesh* isleCornerMesh = myEngine->LoadMesh("isleCorner.x");


	// Create models for each set of positions
	vector<IModel*>checkpointModels = CreateModels(checkpointMesh, checkpoints, CheckPiont);
	vector<IModel*>aisleModels = CreateModels(aisleMesh, aisles, Aisle);
	vector<IModel*>wallModels = CreateModels(wallMesh, walls, Walls);
	vector<IModel*>waterTankModels = CreateModels(waterTankMesh, waterTanks, WaterTank);
	vector<IModel*>tribune1Models = CreateModels(tribune1Mesh, tribune1, Tribune1);
	vector<IModel*>groundModels = CreateModels(groundMesh, ground, Ground);
	vector<IModel*>skyboxModels = CreateModels(skyBoxMesh, skybox, Skybox);
	vector<IModel*>flareModels = CreateModels(flareMesh, flare, Flare);
	vector<IModel*>walkwayModels = CreateModels(walkwayMesh, walkway, Walkway);
	vector<IModel*>tribune3Models = CreateModels(tribune3Mesh, tribune3, Tribune3);	
	vector<IModel*>interstellarModels = CreateModels(interstellarMesh, interstellar, Interstellar);
	vector<IModel*>nonPlayerHoverCarModels = CreateModels(nonplayerHoverCarMesh, nonPlayerHoverCar, NonPlayerHoverCar);
	vector<IModel*>secNonPlayerHoverCarModels = CreateModels(secNonplayerHoverCarMesh, secNonplayerHoverCar, SecNonPlayerHoverCar);
	vector<IModel*>crossModels = CreateModels(crossMesh, cross, Cross);
	vector<IModel*>isleCornerModels = CreateModels(isleCornerMesh, isleCorner, IsleCorner);

	

	const float SPRITE_WIDTH = myEngine->GetWidth() / 4.0f;
	const float SPRITE_HEIGHT = 10.0f;
	ISprite* ui_backdropSprite = myEngine->CreateSprite("ui_backdrop.jpg", SPRITE_WIDTH, SPRITE_HEIGHT, 0.0f);





	IMesh* hoverCarMesh = myEngine->LoadMesh("race2.x");
	IModel* hoverCar = hoverCarMesh->CreateModel(hoverCarPosition.x, hoverCarPosition.y, hoverCarPosition.z);
	const float HOVER_CAR_SCALE = 0.7f;
	hoverCar->Scale(HOVER_CAR_SCALE);



	

	IFont* myFont = myEngine->LoadFont("Comic Sans MS", 36);
	IFont* font = myEngine->LoadFont("Arial", 30);
	IFont* Font = myEngine->LoadFont("Arial", 60);


	// Initialize a variable to keep track of the current song state
	int currentSong = 1;



	// Position the camera relative to the hover car
	positionCamera(myCamera, hoverCar, CAMERA_HEIGHT, CAMERA_DISTANCE);

	myCamera->AttachToParent(hoverCar);
	myEngine->StartMouseCapture();

	GameState currentState = Start;
	float currentCounter = 4.0;

	Vector2D momentum = { 0.0f, 0.0f };
	Vector2D thrust = { 0.0f, 0.0f };
	Vector2D drag = { 0.0f, 0.0f };
	Vector2D facingVector = { 0.0f, 1.0f };

	PlayMusic(currentSong);

	// constants for thrust and turn speeds
	const float FORWARD_THRUST = 10.0f * FRAME_TIME;
	const float BACKWARD_THRUST = -5.0f * FRAME_TIME;
	const float TURN_SPEED = 13.0f * FRAME_TIME;

	const int NUM_CHECKPOINTS = 5;
	vector<bool> checkpointsCrossed(NUM_CHECKPOINTS, false);

	int currentCheckpoint = 0; // Index of the current checkpoint the player must reach
	int totalCheckpoints = checkpointModels.size();
	int currentLap = 1;
	const int totalLaps = 2; 
	int currentStage = 1; // Start from stage 1
	int startLap = 0;
	
	string displayMessageText = "";
	bool displayMessage = false;
	bool raceCompleted = false;


	bool collision = false;

	float raceTime = 0.0f;
	float counterInSecends = 0.1f;
	string displayCounterInSecendsMessageText = "";
	string displayCounterInSecendsMessage = "";
	string displayLapsMessage = "";
	int finalTime;
	bool displayTime = true;

	float nonPlayerHoverCarSpeed = 200.0f * FRAME_TIME;
	bool hasRotated = false;
	bool hasRotatedBack = false;
	bool hasRotatedAt90 = false;
	bool hasRotatedAt28 = false;
	bool hasRotatedAtMinus18 = false;
	bool hasRotatedAtZero = false;
	bool isRaceFinished = false;
	int lapCount = 0;

	float coolDownTimer = 0.0f;
	float BoostTimer = 0.0f;
	bool boostAllowed = true;

	const float nPCSpeed = 200 * FRAME_TIME;
	bool Rotated = false;
	bool rotatedBack = false;
	bool movedNegZ = false; 
	bool movedPosX = false; 
	bool movedPosZ = false;

	const float RACE_OVER_MESSAGE_X = myEngine->GetWidth() / 2 - 78.5;
	const float RACE_OVER_MESSAGE_Y = myEngine->GetHeight() / 1.2;
	const float LOW_HEALTH_MESSAGE_X = 10.0f;
	const float LOW_HEALTH_MESSAGE_Y = 550.0f;
	const float BOOOST_AVAILABLE_MESSAGE_X = 10.0f;
	const float BOOOST_AVAILABLE_MESSAGE_Y = 540.0f;
	const float MIN_HEALTH_TO_ALLOW_BOOST = 30.0f;
	const float REDUCE_AMOUNT = 10.0f;

	// Initialize a flag to keep track of the camera's flipped state
	bool isCameraFlipped = false;


	// The main game loop, repeat until engine is stopped
	while (myEngine->IsRunning())
	{
		// Draw the scene
		myEngine->DrawScene();

		float OLD_X = hoverCar->GetX();
		float OLD_Z = hoverCar->GetZ();
	
		if (myEngine->KeyHit(carHornKey))
		{
			carHornSound();
		}

		if (myEngine->KeyHit(exhuastKey))
		{
			exhaustSound();
		}
	
		displaySpeed(myEngine, myFont, momentum);
		displayHealth(myEngine, myFont, hoverCarHealth);

		const int FPS_DISPLAY_X_POS = 10;
		const int FPS_DISPLAY_Y_POS = 630;
		font->Draw("FPS: " + to_string(myEngine->AverageFPS()), FPS_DISPLAY_X_POS, FPS_DISPLAY_Y_POS, kWhite);

		if (myEngine->KeyHit(changeSongKey)) 
		{ 
			const int MAX_SONGS = 5; // 5 songs to cycle through
			const int FIRST_SONG = 1;

			currentSong++; // Move to the next song
			if (currentSong > MAX_SONGS)
			{
				currentSong = FIRST_SONG; // Loop back to song1 after song3
			}
			PlayMusic(currentSong); 
		}


		float lastCollisionTime = 0.0f; 
		float collisionCooldown = 2.0f; // 2 seconds cooldown between collisions affecting health.

		int averageTime = 0;

		int mouseX = myEngine->GetMouseMovementX();
		myCamera->RotateY(mouseX * MOUSE_SENSITIVITY);


		loadGameDialog(currentState, myFont, ui_backdropSprite, currentCounter, FRAME_TIME, myEngine, userCanPlay);


		for (IModel* secondNPC : secNonPlayerHoverCarModels)
		{
			moveSecondNPC(secondNPC, nPCSpeed, FRAME_TIME, Rotated, rotatedBack, movedNegZ, movedPosX, movedPosZ);

		}

		
			
		if (userCanPlay)
		{

			for (IModel* Nonplayer : nonPlayerHoverCarModels)
			{
				MoveNonPlayerCar(Nonplayer, nonPlayerHoverCarSpeed, FRAME_TIME, hasRotated, hasRotatedBack, hasRotatedAt90,
					hasRotatedAt28, hasRotatedAtMinus18, hasRotatedAtZero, lapCount, isRaceFinished);
			
			}
		

			const float TIME_DIVISOR = 8.0f; // Factor to divide frame time for time calculation
			const int TIME_DISPLAY_Y_POS = 10;

			averageTime = raceTime += (FRAME_TIME / TIME_DIVISOR);
			displayCounterInSecendsMessageText = "Time: " + to_string(averageTime) + "s";
			if (displayTime)
			{
				//Display message for the time to complete a Lap
				myFont->Draw(displayCounterInSecendsMessageText, 0, TIME_DISPLAY_Y_POS);

			}
			

			// Call the camera movement function
			cameraMovement(turnCamLeftKey, turnCamRightKey, forwardCamKey, backwardCamKey, myEngine, myCamera, CAMERA_MOVEMENT_SPEED);

		

			if (myEngine->KeyHit(resetKey))
			{
				myCamera->ResetOrientation();
				const float SET_LOCAL_POSITION_Y_RESET_KEY = 10.0f;
				const float SET_LOCAL_POSITION_Z_RESET_KEY = -35.0f;
				myCamera->SetLocalPosition(0.0f, SET_LOCAL_POSITION_Y_RESET_KEY, SET_LOCAL_POSITION_Z_RESET_KEY); // Reset camera position
				isCameraFlipped = false; // Ensure the flipped state is reset
			}
			if (myEngine->KeyHit(firstPersonCamKey))
			{
				const float SET_LOCAL_POSITION_Y_FIRST_PERSON = 10.0f;
				const float SET_LOCAL_POSITION_Z_FIRST_PERSON = -13.0f;
				myCamera->SetLocalPosition(0.0f, SET_LOCAL_POSITION_Y_FIRST_PERSON, SET_LOCAL_POSITION_Z_FIRST_PERSON);
				isCameraFlipped = false; // Ensure the flipped state is reset
			}

			// When the key is held, flip the camera if it hasn't been flipped already
			if (myEngine->KeyHeld(FlipCameraViewKey) && !isCameraFlipped)
			{
				const int RotateCameraBackwards = 180;
				myCamera->RotateY(RotateCameraBackwards); // This rotates the camera to its "flipped" position
				isCameraFlipped = true; // Mark the camera as flipped
			}
			// When the key is released, reset the camera if it was flipped
			else if (!myEngine->KeyHeld(FlipCameraViewKey) && isCameraFlipped)
			{
				myCamera->ResetOrientation();
				const float ORIGINAL_POSITION_Y = 10.0f;
				const float ORIGINAL_POSITION_Z = -35.0f;
				myCamera->SetLocalPosition(0.0f, ORIGINAL_POSITION_Y, ORIGINAL_POSITION_Z);
				isCameraFlipped = false; // Mark the camera as not flipped
			}


			
			
			


			


			for (int i = 0; i < checkpointModels.size(); i++) 
			{
				IModel* checkpoint = checkpointModels[i];
				if (sphereToBoxCollesion(hoverCar, checkpoint, CHECKPOINT_WIDTH, CHECKPOINT_DEPTH, CAR_RADIUS)) 
				{
					 displayLapsMessage = "Lap " + to_string(currentLap - 1) + "/" + to_string(totalLaps);


					// Ensure the car crosses checkpoints in order and handle lap wrapping
					if (i == (currentStage - 1) % totalCheckpoints) 
					{
						currentStage++; // Move to the next stage

						const float FIRST_DISPLAY_STAGE = 1.0f;
						const int LAST_DISPLAY_STAGE = 5;

						// Check if it's time to increment the lap
						if (currentStage > totalCheckpoints) 
						{
							currentLap++;
							currentStage = FIRST_DISPLAY_STAGE; // Reset stage for next lap
						}

					
						if (currentLap <= totalLaps && currentStage <= totalCheckpoints) 
						{
							int displayStage = ((currentLap - 1) * totalCheckpoints) + currentStage - 1; // Calculate overall stage number
							displayMessageText = "Stage " + to_string(displayStage) + " completed";

							if (displayStage >= FIRST_DISPLAY_STAGE && displayStage <= LAST_DISPLAY_STAGE)
							{
								int index = displayStage - 1;
								const int MOVE_AMOUNT_Y = 1000;
								crossModels[index]->MoveY(MOVE_AMOUNT_Y);
							}
						}

						// Special messages for lap and race completion
						const float FIRST_LAP = 1.0f;
						if (currentStage == FIRST_LAP && currentLap <= totalLaps)
						{
							if (currentLap > FIRST_LAP && currentLap <= totalLaps)
							{
								displayMessageText = "Lap " + to_string(currentLap - 1) + " completed";
								displayLapsMessage = "Lap " + to_string(currentLap - 1) + "/" + to_string(totalLaps);
							   // crossModels = CreateModels(crossMesh, cross, Cross);
								
							}
								
							
						}
						if (currentLap > totalLaps)
						{
							// Race completion message
							displayMessageText = "Race Completed!";
							displayLapsMessage = "Lap " + to_string(totalLaps) + "/" + to_string(totalLaps);
							displayTime = false;

						}
						finalTime = averageTime;
						displayCounterInSecendsMessage = "Total Time is : " + to_string(finalTime) + "s";
						

						displayMessage = true;
					}
				}
			}

			
			if (displayMessage)
			{
				// Display message of checkpoints crossed
				const float DISPLAY_MESSAGE_OF_STAGES_X = ui_backdropSprite->GetX() + (ui_backdropSprite->GetX() / 1.5);
				const float DISPLAY_MESSAGE_OF_STAGES_Y = 20.0f;
				myFont->Draw(displayMessageText, DISPLAY_MESSAGE_OF_STAGES_X, DISPLAY_MESSAGE_OF_STAGES_Y);

				const float DISPLAY_LAPS_MESSAGE_X = 900.0;
				const float DISPLAY_LAPS_MESSAGE_Y = 20.0f;
				font->Draw(displayLapsMessage, DISPLAY_LAPS_MESSAGE_X, DISPLAY_LAPS_MESSAGE_Y);

				
			}
			if (!displayTime)
			{
				myFont->Draw(displayCounterInSecendsMessage, 0, 0, kBlack);
			}

			








			bool hasCollisionOccurred = false; // Reset flag for each frame
			for (IModel* wall : wallModels)
			{
				if (sphereToBoxCollesion(hoverCar, wall, WALL_WIDTH, WALL_DEPTH, CAR_RADIUS))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);
					
				}
			}

			for (IModel* aisle : aisleModels)
			{
				if (sphereToBoxCollesion(hoverCar, aisle, ISLE_WIDTH, ISLE_DEPTH, CAR_RADIUS))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);
				}
			}

			for (IModel* waterTank : waterTankModels)
			{
				if (sphereToBoxCollesion(hoverCar, waterTank, TANK_WIDTH, TANK_DEPTH, CAR_RADIUS))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);
				}
			}

			for (IModel* tribune3 : tribune3Models)
			{
				if (sphereToBoxCollesion(hoverCar, tribune3, TRIBUNE3_WIDTH, TRIBUNE3_DEPTH, CAR_RADIUS))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);
					
				}
			}


			for (IModel* nonPlayerCar : nonPlayerHoverCarModels)
			{
				if (sphereToBoxCollesion(hoverCar, nonPlayerCar, NON_PLAYER_CAR_WIDTH, NON_PLAYER_CAR_DEPTH, CAR_RADIUS))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);

				}
			}

			for (IModel* secNPC : secNonPlayerHoverCarModels)
			{
				if (sphereToBoxCollesion(hoverCar, secNPC, NON_PLAYER_CAR_WIDTH, NON_PLAYER_CAR_DEPTH, CAR_RADIUS))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);
				}
			}

			for (IModel* chepointLeg : isleCornerModels)
			{
				if (sphereToBoxCollesion(hoverCar, chepointLeg, CHECKPOINT_LEG_WIDTH, CHECKPOINT_LEG_DEPTH, CAR_RADIUS))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);
				}
			}




			/*for (IModel* checkpiont : checkpointModels)
			{
				if (pointToBoxCollesion(hoverCar, checkpiont, CHECKPOINT_WIDTH))
				{
					hasCollisionOccurred = true;
					movent2DCollission(hoverCar, momentum, thrust, drag, facingVector);
				}
			}*/




			// Check if a collision has occurred and if the cooldown period has elapsed since the last collision
			if (hasCollisionOccurred && myEngine->Timer() - lastCollisionTime > collisionCooldown)
			{
				// Calculate the amount to reduce
				int reductionAmount = min(hoverCarHealth, REDUCE_AMOUNT);

				// Reduce the hover car's health, ensuring it doesn't go below 0
				hoverCarHealth -= reductionAmount;

				// Save the reduced amount in a variable
				int savedReduction = reductionAmount;
				Font->Draw(to_string(savedReduction), 200, 200, kRed);
	
				// Update the last collision time to the current frame time to start the cooldown timer
				lastCollisionTime = myEngine->Timer();
			
			}

			// Check the hover car's health status 
			if (hoverCarHealth > MIN_HEALTH_TO_ALLOW_BOOST)
			{
				// If health is above 30, allow normal control with boost functionality
				controlHoverCar(hoverCar, myEngine, FORWARD_THRUST, BACKWARD_THRUST, TURN_SPEED,
					wallModels, checkpointModels, momentum, thrust, drag,
					facingVector, CHECKPOINT_WIDTH, boostAllowed, boostKey, turnCarLeftKey,
					turnCarRightKey, backwardCarKey, forwardCarKey, BoostTimer,
					FRAME_TIME, coolDownTimer, myFont, OLD_X, OLD_Z, font);

				// Display a message indicating that boost is available
				font->Draw("Boost are Available! ", BOOOST_AVAILABLE_MESSAGE_X, BOOOST_AVAILABLE_MESSAGE_Y, kGreen);
			}
			else if (hoverCarHealth <= MIN_HEALTH_TO_ALLOW_BOOST && hoverCarHealth > 0)
			{
				
				// If health is below 30, allow normal control without boost functionality
				font->Draw("Health is Low No Boost Left! ", LOW_HEALTH_MESSAGE_X, LOW_HEALTH_MESSAGE_Y, kRed);

				controlHoverCarWithoutBoost(hoverCar, myEngine, FORWARD_THRUST, BACKWARD_THRUST, TURN_SPEED,
					wallModels, checkpointModels, momentum, thrust, drag, facingVector, CHECKPOINT_WIDTH, 
					turnCarLeftKey, turnCarRightKey, backwardCarKey, forwardCarKey, FRAME_TIME, myFont, OLD_X, OLD_Z, font);
			}
			else if (hoverCarHealth <= 0)
			{
				// If health is 0 or below, the game is over
				myFont->Draw("Race Over", RACE_OVER_MESSAGE_X, RACE_OVER_MESSAGE_Y, kRed);
					
			}
		}

		if ((raceCompleted || hoverCarHealth <= 0) && myEngine->KeyHit(restartKey))
		{
			 // Call InitializeGame to reset the game state
		     InitializeGame(myEngine, hoverCar, checkpointModels, hoverCarHealth, currentSong, currentState, currentCounter,
				 momentum, thrust, drag, facingVector, currentLap, currentStage, displayTime, userCanPlay, raceTime);
    
			 PlayMusic(currentSong); 
		}


		// Stop if the Escape key is pressed
		if (myEngine->KeyHit(exitKey))
		{
			myEngine->Stop();
		}
	}
		

	// Delete the 3D engine now we are finished with it
	myEngine->Delete();

	
}

