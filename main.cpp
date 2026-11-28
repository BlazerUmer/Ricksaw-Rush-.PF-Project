#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;
// assests is file where all models are stored it the intial positon from which files are accessed 
//
const string DATA_DIR = string(GetApplicationDirectory()) + "assets/";
//--------------MAXIMUM VALUES--------------------------
//===========================================================================
const int max_gates = 8;                // total pickup and drop stops 
const int max_walls = 400;              // total walls 
const int max_levels = 3;
const int name_length = 10;              // max name of user lenght is 10 
const int max_stat = 5;           // stat board where max 5 names allowed 
const int max_score = max_stat;
//==================================================================================
// --------------STAT TABEL CONTENT
//======================================================================================
const int game_index = 0, cash_index = 1, best_trip_index = 2, deleveries_index = 3, trip_time_index = 4; // indexes value
const int stat_count = 5;
#define MAX_GATES max_gates
#define MAX_WALLS max_walls
#define MAX_LEVELS max_levels
#define NAME_LEN name_length
#define MAX_SCORES max_score
#define STAT_COUNT stat_count
#define STAT_GAMES game_index
#define STAT_CASH cash_index
#define STAT_BEST_TRIP best_trip_index
#define STAT_DELIVERIES deleveries_index
#define STAT_TRIP_TIME trip_time_index
#define GX 0
#define GZ 1
#define AX 0
#define AZ 1
#define BX 2
#define BZ 3
#define THICK 4
#define RICKSHAW_RADIUS rick_rad
#define WALL_DRAG wall
#define accel forw
#define rev_accel back
#define max_rev max_accel
#define MIN_MOOD (1.0f - fare_reduction)
#define SHORT_TRIP short_dis
#define MEDIUM_TRIP medium_dis
#define REWARD_SHORT reward_short
#define REWARD_MEDIUM reward_medium
#define REWARD_LONG reward_long
#define BONUS_TIME bonus_time
#define STOP_RADIUS stop_rad
#define HIT_MIN_SPEED min_hit_speed
#define HIT_FINE fine
#define HIT_COOLDOWN max_hit
#define CAMERA_SMOOTH camera_smooth
#define STATE_NAME name
#define STATE_OVER over
#define map_min_x min_map_x
#define map_min_z min_map_z
//===================================================================================
//--------------------------- game states
//==============================================================================
// total states of game 
const int menu = 0, play = 1, pause = 2, level_compl = 3;
const int name = 4, over = 5, stats_state = 6, settings = 7;
//============================================================================
// driving
const float forw = 14.0f;
const float brake = 25.0f;
const float back = 8.0f;
const float max_accel = 6.0f;         // max speed moving backwards or else keep moving back
const float fric = 8.0f;            // fric as if stops moving comes to rest after time
const float steer_speed = 100.0f;
const float rick_rad = 1.75f;         // so that rick block and wall block 
//dont collide result in collision x 
// distance to maintained fromm x thickness of wall
const float wall = 0.93f;       // 7% of speed lost after just scraping or touching the walls
const float camera_smooth = 8.0f;
const float stop_rad = 8.0f;         // close to stop radius that it considers pickup or drop
//--- money and time
const float short_dis = 250.0f;
const float medium_dis = 500.0f;
const int reward_short = 200;
const int reward_medium = 400;
const int reward_long = 700;
const float bonus_time = 20.0f;           // extra time if not completed with in limit 
// wait_time: the fare shrinks the longer the passenger rides(rickshaw takes longer to deliver)
const float wait_time = 60.0f;        // seconds until the passenger is at minimum mood
const float fare_reduction = 0.5f;              // fare never drops below 50%
// crash penalty
const float min_hit_speed = 5.0f;         // slower bumps are not considered as fines
const int fine = 20;
const float max_hit = 1.0f;          // one fine per second at most
// minimap
const int MINIMAP_SIZE = 170;
//=====================================DATA==============================
// ---- map ----
float gates[max_gates][2];                  // [gate index ][gx and  gz ]
// default time for each level 90,80,70
const float default_time[max_levels] = { 90.0f, 80.0f, 70.0f };
// number of passengers with wach level increases with level 
const int default_target[max_levels] = { 3, 4, 5 };
// max speed increases as delevires increases with levels
const float default_max_speed[max_levels] = { 20.0f, 22.0f, 24.0f };
string gate_name[max_gates];                // each gate has a name
int gate_count = 0;
float gateDist[max_gates][max_gates];       // distance between every pair of gates
// from other gate 
float walls[max_walls][5];                  // [wall][ax,az ,bx,bz, thick]
int wall_count = 0;

float road_y = 0.5f;      // slighlty above models so that it doesnt get sinked in models               
float start_x = 0.0f;
float start_z = 0.0f;
float start_heading = 0.0f;
float heading_deg = 0.0f;
float direction = 0.0f;                  // direction from where it starts 
// minimap scaling 
float min_map_x = 0.0f, min_map_z = 0.0f;
float map_scale = 1.0f;      // zoom factor as zoomed out 
// ---- models 
Model map_model = { 0 };
Model rickshaw_model = { 0 };
Model passenger_model = { 0 };
//---main menu
Texture2D menuBackground = { 0 };
//---Menu buttons
Rectangle playButton = { 590, 250, 260, 96 };
Rectangle statsButton = { 605, 347, 245, 70 };
Rectangle settingsButton = { 605, 417, 245, 62 };
Rectangle quitButton = { 605, 480, 245, 67 };
// ---- rickshaw ----
float rick_x = 0.0f;
float rick_z = 0.0f;
float start_direction = 0.0f;
float speed = 0.0f;
// ---- level settings ----
int level = 1;
float level_time = 90.0f;
int level_target = 3;
float level_max_speed = 20.0f;
// Adjustable driving settings (changed from the Settings screen).
float setting_max_speed = 1.0f;
float setting_acceleration = 1.0f;
float setting_braking = 1.0f;
float setting_steering = 1.0f;
int settings_selection = 0;
// ---- mission ----
int pickup_gate = 0;
int drop_gate = 1;
bool has_passenger = false;
int passenger_mesh = 0;             // three types of passenger models to chose random
int cash = 0;
float time_left = 90.0f;
float mission_time = 0.0f;                  // seconds since the current passenger got in
int deliveries = 0;                         // deliveries in this level
bool level_done = false;
// ---- crash tracking 
int hits = 0;
float hit_cooldown = 0.0f;
float hit_flash = 0.0f;
// ---- run statistics
int run_deliveries = 0;
int run_best_trip = 0;
float run_trip_time = 0.0f;
bool run_won = false;
// ---- saved data 
int high_scores[MAX_SCORES];
string high_names[MAX_SCORES];
int stats[STAT_COUNT];
string player_name = "";                      // PLAYER NAME
//=========================== SMALL FUNCTIONS =======================
bool fileExists(const string& path)
{
    ifstream file(path);
    return file.is_open();
}
float  dis = 0;
float distanceSquared(float ax, float az, float bx, float bz)
{
    float dx = ax - bx;
    float dz = az - bz;
    dis = dx * dx + dz * dz;
    return dis;
}
int randomGateExcept(int excludedGate)
{
    int selected;
    do
    {
        selected = GetRandomValue(0, gate_count - 1);
    } while (selected == excludedGate);
    return selected;
}


//                          FILE LOADING
// ------map 
bool loadMapData()
{
    ifstream file(DATA_DIR + "map_data.txt");
    if (!file.is_open())
    {
        return false;               // checks either file opens or not if not func closes
    }

    gate_count = 0;
    bool haveRoadY = false;
    float startY = road_y;
    string line;
    while (getline(file, line))             // reads each lin frm accesed file
    {
        if (line.empty() || line[0] == '#')
        {
            continue;                  // used to skip empty and commented lines or will try to process those 
        }
        istringstream words(line);      // reads the line as for input  and given to words
        string tag;
        if (words >> tag)       // it also for to check either succfully text read
            //  extracted text passed down to tag 
        {
            if (tag == "ROAD_Y")
            {
                words >> road_y;        // reads next value stored as word from respetive line
                // and stores in variable
                haveRoadY = true;           // records road height found
            }
            else if (tag == "RICKSHAW_START")
            {
                string headingText;             // direction like north,south etc
                // stores multiple values as stored as spaces or words in .txt file
                words >> start_x >> startY >> start_z >> headingText >> start_heading;
            }
            // its the gate information their cordinates and stores them in respective 
            // arrays 
            else if (tag == "GATE" && gate_count < MAX_GATES)
            {

                words >> gate_name[gate_count] >> gates[gate_count][GX] >> gates[gate_count][GZ];
                gate_count++;
            }
        }


    }
    file.close();
    return gate_count >= 2;

}
// ----collisons walls 
bool loadWalls()
{
    ifstream file(DATA_DIR + "collision_walls.txt");
    if (file.is_open())
    {

        file >> wall_count;     // reads total walls and give to wall_count
        if (wall_count > max_walls)
        {
            wall_count = max_walls;     // ede case if wall count greater written in txt
        }

        bool ok = true;
        for (int i = 0; i < wall_count && ok; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (!(file >> walls[i][j]))
                {
                    wall_count = i;                   // if doesnt contain value it to rturned as false
                    // wall location 
                    ok = false;
                    break;
                }
            }
        }
        file.close();
        if (wall_count > 0)
        {
            return true;
        }
    }
    return false;
}
//-------------LEVELS
//   TIME 90
//   DELIVERIES 3
//   MAX_SPEED 20
bool loadLevel(int n)
{
    // selects level acording to array index
    level_time = default_time[n - 1];      // as from 0 to n and n from 1 to n 
    level_target = default_target[n - 1];
    level_max_speed = default_max_speed[n - 1];
    // converts to_string(n) number n in to string i.e one
    ifstream file(DATA_DIR + "level" + to_string(n) + ".txt");
    if (file.is_open())
    {
        string line;
        while (getline(file, line))     // gets a single line by line from file
        {
            if (line.empty() || line[0] == '#')
            {
                continue;
            }
            istringstream words(line);  // gets word from line 
            string tag;
            if ((words >> tag))  // if word  doent get a tag  loop continue 
            {
                // according to tag assigns value to each
                if (tag == "TIME")
                {
                    words >> level_time;
                }
                else if (tag == "DELIVERIES")
                {
                    words >> level_target;
                }
                else if (tag == "MAX_SPEED")
                {
                    words >> level_max_speed;
                }
            }

        }
    }
    file.close();
    return true;
}
// load 3d models 
bool loadModels()
{
    string mapPath = DATA_DIR + "rickshaw_map.glb";
    string rickshawPath = DATA_DIR + "rickshaw.glb";
    string passengerPath = DATA_DIR + "passengers.glb";

    if (!fileExists(mapPath) || !fileExists(rickshawPath) || !fileExists(passengerPath))
    {
        return false;   // an edge case where paths are not present 
    }
    // load model arguments converts paths address in to format required as to access
    //i.e assets/maps/lahore.obj
    map_model = LoadModel(mapPath.c_str());
    rickshaw_model = LoadModel(rickshawPath.c_str());
    passenger_model = LoadModel(passengerPath.c_str());
    if (map_model.meshCount > 0 && rickshaw_model.meshCount > 0 && passenger_model.meshCount > 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// remove models when no longer required 
void unloadModels()
{
    if (map_model.meshCount > 0)
    {
        UnloadModel(map_model);
    }
    if (rickshaw_model.meshCount > 0)
    {
        UnloadModel(rickshaw_model);
    }
    if (passenger_model.meshCount > 0)
    {
        UnloadModel(passenger_model);
    }
}
// distance of each gate from other 
void buildGateDistances()
{                                           //// it will be later used for 
    for (int i = 0; i < gate_count; i++)    //to place fare of gate based distance
    {
        for (int j = 0; j < gate_count; j++)
        {
            float dx = gates[i][GX] - gates[j][GX];
            float dz = gates[i][GZ] - gates[j][GZ];

            gateDist[i][j] = dx * dx + dz * dz;
        }
    }
}
// map bounds to form a minu map 
void computeMapBounds()
{
    // finding  area of each gate 
    float minX = gates[0][GX];
    float maxX = gates[0][GX];
    float minZ = gates[0][GZ];
    float maxZ = gates[0][GZ];
    // finding minimum and maximum value of x and z of complete map
    for (int i = 0; i < gate_count; i++)
    {
        if (gates[i][GX] < minX)
        {
            minX = gates[i][GX];
        }
        if (gates[i][GX] > maxX)
        {
            maxX = gates[i][GX];
        }
        if (gates[i][GZ] < minZ)
        {
            minZ = gates[i][GZ];
        }
        if (gates[i][GZ] > maxZ)
        {
            maxZ = gates[i][GZ];
        }
    }
    // gets beg and end point of each wall and outer boundary of each wall
    for (int i = 0; i < wall_count; i++)
    {
        for (int end = 0; end < 2; end++)         // end 0 = point A, end 1 = point B
        {
            float wx, wz;

            if (end == 0)               // 0 means starting point
            {                           // 1 means ending point
                wx = walls[i][AX];
            }
            else
            {
                wx = walls[i][BX];
            }

            if (end == 0)
            {
                wz = walls[i][AZ];
            }
            else
            {
                wz = walls[i][BZ];
            }
            if (wx < minX)
            {
                minX = wx;
            }
            if (wx > maxX)
            {
                maxX = wx;
            }
            if (wz < minZ)
            {
                minZ = wz;
            }
            if (wz > maxZ)
            {
                maxZ = wz;
            }
        }
    }

    float rangeX = maxX - minX;         // maximum width  of minimap
    float rangeZ = maxZ - minZ;         // maximum length of minimap
    float range;
    if (rangeX > rangeZ)
    {
        range = rangeX;
    }
    else
    {
        range = rangeZ;
    }
    if (range < 1.0f)
    {
        range = 1.0f;
    }
    // map size 10 world unit  small and range 
    map_min_x = minX;
    map_min_z = minZ;
    map_scale = (MINIMAP_SIZE - 10) / range;
}

//-------------------------HIGH SCORES AND LIFETIME STATS------------------------------
void loadHighScores(int scores[], string names[])
{
    for (int i = 0; i < MAX_SCORES; i++)
    {
        scores[i] = { 0 };
        names[i] = { '_' };
    }
    ifstream file(DATA_DIR + "highscores.txt");
    if (!file.is_open())
    {
        return;
    }
    //---------HIGH SCORES
        // Reads player names and scores from the file.
    for (int i = 0; i < MAX_SCORES; i++)
    {
        if (!(file >> names[i] >> scores[i]))
        {
            break;
        }
    }
    file.close();
}
// Saves player names and scores in a file.
void saveHighScores(const int scores[], const string names[])
{
    ofstream file(DATA_DIR + "highscores.txt");
    // Stops if the file cannot be opened.
    if (!file.is_open())
    {
        return;
    }
    // Saves all player names and scores.
    for (int i = 0; i < MAX_SCORES; i++)
    {
        file << names[i] << " " << scores[i] << "\n";
    }
    file.close();
}
// Checks if the new score is good enough for the high-score list.
bool qualifiesForHighScore(const int scores[], int newScore)
{
    if (newScore > 0)
    {
        if (newScore > scores[max_score - 1])
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

// Adds a new score in the correct position.
void addHighScore(int scores[], string names[], int newScore, const string& newName)
{
    // Starts by assuming the score does not fit.
    int pos = max_score;
    // Finds the correct position for the new score.
    for (int i = 0; i < max_score; i++)
    {
        if (newScore > scores[i])
        {
            pos = i;
            break;
        }
    }
    // Stops if the score is not high enough.
    if (pos == max_score)
    {
        return;
    }
    // Moves lower scores down to make space.
    for (int i = max_score - 1; i > pos; i--)
    {
        scores[i] = scores[i - 1];
        names[i] = names[i - 1];
    }
    // Places the new player's name and score.
    scores[pos] = newScore;
    names[pos] = newName;
}
//                        PLAYER STATS
// Loads saved player statistics from the file.
void loadStats(int s[])
{
    // Starts all statistics at zero.
    for (int i = 0; i < STAT_COUNT; i++)
    {
        s[i] = 0;
    }
    // Opens the statistics file.
    ifstream file(DATA_DIR + "stats.txt");
    // Stops if the file cannot be opened.
    if (!file.is_open())
    {
        return;
    }
    // Reads saved statistics.
    for (int i = 0; i < STAT_COUNT; i++)
    {
        if (!(file >> s[i]))
        {
            break;
        }
    }
    file.close();
}
// Saves player statistics in the file.
void saveStats(const int s[])
{
    ofstream file(DATA_DIR + "stats.txt");

    // Stops if the file cannot be opened.
    if (!file.is_open())
    {
        return;
    }

    // Saves all statistics.
    for (int i = 0; i < STAT_COUNT; i++)
    {
        file << s[i] << "\n";  // writes each val of s into file 
    }

    file.close();
}

//                  COLLISION AND MOVEMENT

// Checks if the rickshaw touches a wall and pushes it away.
bool resolveWalls(float w[][5], int count, float& px, float& pz, float& spd)
{
    bool touched = false;

    // Checks every wall.
    for (int i = 0; i < count; i++)
    {
        // Finds the distance between the two ends of the wall.
       // AB = B - A vector
        float abx = w[i][BX] - w[i][AX];      // each wall has diff x a md z point of start and end
        float abz = w[i][BZ] - w[i][AZ];

        float length = abx * abx + abz * abz;

        // Skips the wall if its length is almost zero.
        if (length < 0.0001f)
        {
            continue;
        }

        // project of a point on line segment its dot product 
        //AP · AB = |AP| × |AB| × cos(angle)
        // AND DIVIDING IT BY length gives absolute value of gives
        // ap x cos(angle)

        // it gives us distance from the respective from wall to rickshaw
        float t = ((px - w[i][AX]) * abx + (pz - w[i][AZ]) * abz) / length;

        // Keeps the position between the two ends of the wall and not lets its be mid of it 
        if (t < 0.0f)
        {
            t = 0.0f;           // 0 is starting point of wall 
        }

        if (t > 1.0f)
        {
            t = 1.0f;           // 1 is ending point 
        }

        // Gets the closest X and Z positions on the wall
        // A + AB(t) = p(t)
        // finds closest point to clamped wall
        float closestX = w[i][AX] + abx * t;
        float closestZ = w[i][AZ] + abz * t;

        // Finds the distance between the rickshaw and the wall
        float dx = px - closestX;
        float dz = pz - closestZ;
        float distance = sqrt(dx * dx + dz * dz);

        // Finds how close the rickshaw can get to the wall
        float minimumDistance = RICKSHAW_RADIUS + w[i][THICK] * 0.5f;

        //minimum distance from wall otherwise which results in a collision

        // Checking  if the rickshaw is touching the wall
        if (distance < minimumDistance)
        {
            // Gives a default direction if distance is almost zero
            if (distance < 0.0001f)
            {
                dx = 1.0f;
                dz = 0.0f;
                distance = 1.0f;
            }

            // how far after rickshaw moves back how much

            float push = minimumDistance - distance;

            // we want direction and pushed how much and move to new position 
            // using unit vector formula DIRECTIONX = DX/D where dx is differnce and d is distance
            px += (dx / distance) * push;
            pz += (dz / distance) * push;

            spd *= WALL_DRAG;   // wall scraping speed  loss

            touched = true;
        }
    }

    // a check in  the game if the rickshaw touched a wall
    return touched;
}


// W = accelerate, S = brake or reverse, A/D = steer.
void moveRickshaw(float dt, float maxSpeed,
    float& px, float& pz,
    float& heading, float& spd)
{
    // 1. W increases speed.
    if (IsKeyDown(KEY_W))
    {
        spd += accel * setting_acceleration * dt;
    }

    // 2. S applies brakes or moves backward.
    if (IsKeyDown(KEY_S))
    {
        if (spd > 0.0f)
        {
            spd -= brake * setting_braking * dt;
        }
        else
        {
            spd -= rev_accel * setting_acceleration * dt;
        }
    }

    // 3. Reduces speed when neither W nor S is pressed.
    if (!IsKeyDown(KEY_W) && !IsKeyDown(KEY_S))
    {
        if (spd > 0.0f)
        {
            spd -= fric * dt;

            if (spd < 0.0f)
            {
                spd = 0.0f;
            }
        }
        else if (spd < 0.0f)
        {
            spd += fric * dt;

            if (spd > 0.0f)
            {
                spd = 0.0f;
            }
        }
    }

    // 4. Keeps speed within the allowed limits.
    if (spd > maxSpeed)
    {
        spd = maxSpeed;
    }

    if (spd < -max_rev)
    {
        spd = -max_rev;
    }

    // 5. Makes speed positive for steering and movement.
    float direction;

    if (spd >= 0.0f)
    {
        direction = 1.0f;
    }
    else
    {
        direction = -1.0f;
    }

    // heading is angle ( Δθ  = ω * t) w = steer_speed * direction ( circular velocity)
    // a increases angle
    // d decreases angle


    // A turns left.

    if (IsKeyDown(KEY_A))
    {
        heading += steer_speed * setting_steering * direction * dt;
    }

    // D turns right.
    if (IsKeyDown(KEY_D))
    {
        heading -= steer_speed * setting_steering * direction * dt;
    }

    // Converts the direction into radians.
    float rad = heading * DEG2RAD;

    // Moves the rickshaw in the direction it is facing

    px += sin(rad) * spd * dt;  //    Vx = |v|cosθ   (X2-X1) = Vx * t

    pz += cos(rad) * spd * dt;//    Vz = |v|sinθ   (z2-z1) = Vz * t
}


//                        MISSION LOGIC

// Calculates how happy or unhappy  the passenger is based on which fare 
float getPassengerMood(float elapsed)
{
    float mood = 1.0f;
    mood = mood - (elapsed * 0.008f);   // with time mood dec at 0.008 rate
    if (mood < MIN_MOOD)
    {
        mood = MIN_MOOD;
    }
    return mood;
}

// Calculates the money earned from a passenger depending on distance 
int getFare(int from, int to, float elapsed)
{
    // Gets the distance between the two gates
    float d = gateDist[from][to];

    int base = reward_long;

    // Selects the reward according to trip distance
    if (d < SHORT_TRIP)
    {
        base = REWARD_SHORT;
    }
    else if (d < MEDIUM_TRIP)
    {
        base = REWARD_MEDIUM;
    }

    // Reduces the reward if the passenger mood is bad
    return (int)(base * getPassengerMood(elapsed));
}

// Selects a random passenger model as 3 model of people
void pickRandomPassenger()
{
    if (passenger_model.meshCount > 0)
    {
        passenger_mesh = GetRandomValue(0, passenger_model.meshCount - 1);
    }
}

// Resets everything and prepares a new level
void startLevel(int n)
{
    level = n;

    // Loads the level map and settings
    loadLevel(n);

    // Places the rickshaw at its starting position
    rick_x = start_x;
    rick_z = start_z;
    heading_deg = start_heading;
    speed = 0.0f;

    // Resets level time and mission information
    time_left = level_time;
    mission_time = 0.0f;
    deliveries = 0;

    // Starts without a passenger
    has_passenger = false;

    // Marks the level as not completed
    level_done = false;

    // Resets collision effects
    hit_cooldown = 0.0f;
    hit_flash = 0.0f;

    // Selects pickup and drop-off gates
    pickup_gate = randomGateExcept(-1);
    drop_gate = randomGateExcept(pickup_gate);

    // Selects a random passenger
    pickRandomPassenger();
}

// Starts a completely new game.
void startNewRun()
{
    cash = 0;
    hits = 0;
    run_deliveries = 0;
    run_best_trip = 0;
    run_trip_time = 0.0f;
    run_won = false;

    // Starts from level 1.
    startLevel(1);
}

// Handles passenger pickup and drop-off
void updatePassenger(float dt, float px, float pz)
{
    // Counts time while carrying a passenger
    if (has_passenger)
    {
        mission_time += dt;         // when new passenger previous time + new time for mission
    }

    // Selects the target gate
    int target;

    // if passngger then to respective gate as gate either pickup or dropup
    if (has_passenger)
    {
        target = drop_gate;
    }
    else
    {
        target = pickup_gate;
    }

    // Checks if the rickshaw has reached the target gate
    // there is a imaginary circle around gate at which rickshaw comes it interacts drops or pickups

    if (distanceSquared(px, pz, gates[target][GX], gates[target][GZ]) < STOP_RADIUS * STOP_RADIUS)
    {
        // Picks up a passenger if there is none
        if (!has_passenger)
        {                                   // no passenger and picks up a passenger
            has_passenger = true;
            mission_time = 0.0f;

            // Selects a different drop-off gate
            drop_gate = randomGateExcept(pickup_gate);
        }
        else
        {                               // there is a passneger and you caryy further ops

            // Calculates money earned from the trip
            int fare = getFare(pickup_gate, drop_gate, mission_time);

            // Adds money and extra time
            // new passenger and time left adds to time left
            cash += fare;
            time_left += BONUS_TIME;

            // Updates delivery records

            deliveries++;
            run_deliveries++;      //total deliveries of the game  
            run_trip_time += mission_time;      //total trips time

            // Saves the best trip reward

            if (fare > run_best_trip)
            {
                run_best_trip = fare;
            }

            // Removes the passenger

            has_passenger = false;
            mission_time = 0.0f;

            // Checks if the level is completed

            if (deliveries >= level_target)
            {
                level_done = true;
            }

            // Selects the next passenger and pickup gate

            pickup_gate = randomGateExcept(drop_gate);
            pickRandomPassenger();
        }
    }
}


// Updates everything happening during gameplay
void updateGame(float dt)
{
    // Decreases remaining game time

    time_left -= dt;            // with passage of time , time left decreases

    // Reduces collision timers
    //  
    if (hit_cooldown > 0.0f)
    {
        hit_cooldown -= dt;        // time after anither hit 
    }

    if (hit_flash > 0.0f)
    {
        hit_flash -= dt;            // visual after a collision
    }

    // Moves the rickshaw

    moveRickshaw(dt, level_max_speed * setting_max_speed, rick_x, rick_z, heading_deg, speed);

    // Saves speed before collision slows it down

    float impact = fabs(speed);

    // Checks and handles wall collisions.
    bool touched = resolveWalls(walls, wall_count, rick_x, rick_z, speed);

    // Checks if the collision should count as a hit.
    if (touched && hit_cooldown <= 0.0f && impact > HIT_MIN_SPEED)
    {
        hits++;
        cash -= HIT_FINE;

        // Prevents money from becoming negative.
        if (cash < 0)
        {
            cash = 0;
        }

        // Starts collision timers.
        hit_cooldown = HIT_COOLDOWN;
        hit_flash = 0.4f;
    }

    // Checks passenger pickup and delivery.
    updatePassenger(dt, rick_x, rick_z);
}


// Called when the game ends.
void finishRun(int& state, bool won)
{
    run_won = won;

    // Updates total player statistics.
    stats[STAT_GAMES]++;
    stats[STAT_CASH] += cash;

    if (run_best_trip > stats[STAT_BEST_TRIP])
    {
        stats[STAT_BEST_TRIP] = run_best_trip;
    }

    stats[STAT_DELIVERIES] += run_deliveries;
    stats[STAT_TRIP_TIME] += (int)run_trip_time;

    // Saves updated statistics.
    saveStats(stats);

    // Clears the player name.
    player_name = "";

    // Shows the name screen if the score qualifies.
    if (qualifiesForHighScore(high_scores, cash))
    {
        state = STATE_NAME;
    }
    else
    {
        state = STATE_OVER;
    }
}


//                            CAMERA

// Immediately places the camera behind the rickshaw
void snapCamera(Camera3D& cam)
{
    // Gets the direction the rickshaw is facing
    float a = heading_deg * DEG2RAD;

    // Places the camera behind and above the rickshaw
    // x = r sin a
    cam.position = {
        rick_x - sin(a) * 10.0f,
        road_y + 6.0f,
        rick_z - cos(a) * 10.0f
    };

    // Makes the camera look towards the rickshaw
    cam.target = {
        rick_x,
        road_y + 1.0f,
        rick_z
    };
}

// Smoothly follows the rickshaw while driving
void followCamera(Camera3D& cam, float dt)
{
    // Gets the direction the rickshaw is facing
    float a = heading_deg * DEG2RAD;

    // Calculates where the camera should be
    Vector3 desired =
    {
        rick_x - sin(a) * 10.0f,
        road_y + 6.0f,
        rick_z - cos(a) * 10.0f
    };

    // Calculates how smoothly the camera should move
    float k = CAMERA_SMOOTH * dt;    //

    // Prevents the camera from moving too much
    if (k > 1.0f)
    {
        k = 1.0f;
    }

    // Smoothly moves the camera towards the rickshaw
    //Pnew = Pcurrent + (Ptarget - Pcurrent)*k
    cam.position.x += (desired.x - cam.position.x) * k;
    cam.position.y += (desired.y - cam.position.y) * k;
    cam.position.z += (desired.z - cam.position.z) * k;

    // Keeps the camera looking at the rickshaw.
    cam.target = {
        rick_x,
        road_y + 1.0f,
        rick_z
    };
}



//                              DRAWING

    // prints text on the sreen 
    //.c_str() used as raylib expects c style string
void drawString(const string& text, int posX, int posY, int fontSize, Color color)
{
    DrawText(text.c_str(), posX, posY, fontSize, color);
}

// prints text at center 

void drawCentered(const string& text, int posY, int fontSize, Color color)
{
    int w = MeasureText(text.c_str(), fontSize);
    DrawText(text.c_str(), (GetScreenWidth() - w) / 2, posY, fontSize, color);
}

// Checks whether the mouse clicked inside a button area for menue
bool buttonClicked(Rectangle button)
{
    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, button) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return true;
    }
    return false;
}

void drawMainMenu(bool modelsLoadedOK)
{
    ClearBackground(BLACK);
    // Draws the menu image across the entire window
    DrawTexturePro(
        menuBackground,
        // Original image dimensions
        { 0, 0,(float)menuBackground.width,(float)menuBackground.height },
        // Destination screen dimensions
        { 0, 0,(float)GetScreenWidth(), (float)GetScreenHeight() },
        { 0, 0 },
        0.0f,
        WHITE
    );

    // Displays an error if the game assets are unavailable.
    if (!modelsLoadedOK)
    {
        DrawRectangle(10, 10, 480, 35, Fade(BLACK, 0.7f));
        DrawText("Game models could not load!", 20, 17, 20, RED);
    }
}

void drawPassenger(float px, float pz)
{
    if (passenger_model.meshCount > 0)
    {
        int mesh = passenger_mesh % passenger_model.meshCount;
        Matrix transform = MatrixTranslate(px, road_y, pz);
        DrawMesh(passenger_model.meshes[mesh], passenger_model.materials[passenger_model.meshMaterial[mesh]], transform);
    }
}
void drawSettingsScreen()
{
    ClearBackground(DARKBLUE);

    drawCentered("SETTINGS", 45, 50, GOLD);
    drawCentered("Use UP/DOWN to select and LEFT/RIGHT to adjust", 105, 21, WHITE);

    Color maxColor = WHITE;
    Color accelColor = WHITE;
    Color brakeColor = WHITE;
    Color steerColor = WHITE;

    if (settings_selection == 0) maxColor = YELLOW;
    else if (settings_selection == 1) accelColor = YELLOW;
    else if (settings_selection == 2) brakeColor = YELLOW;
    else if (settings_selection == 3) steerColor = YELLOW;

    drawCentered("Maximum speed: " + to_string((int)(setting_max_speed * 100.0f)) + "%", 175, 27, maxColor);
    drawCentered("Acceleration: " + to_string((int)(setting_acceleration * 100.0f)) + "%", 225, 27, accelColor);
    drawCentered("Braking power: " + to_string((int)(setting_braking * 100.0f)) + "%", 275, 27, brakeColor);
    drawCentered("Steering sensitivity: " + to_string((int)(setting_steering * 100.0f)) + "%", 325, 27, steerColor);

    drawCentered("CONTROLS", 385, 24, GOLD);
    drawCentered("W = Accelerate    S = Brake / Reverse", 420, 20, WHITE);
    drawCentered("A = Turn Left    D = Turn Right    P = Pause", 450, 20, WHITE);
    drawCentered("R = Reset settings", 480, 20, LIGHTGRAY);
    drawCentered("Press ESC or ENTER to return", 540, 22, GREEN);
}

void drawWastedScreen()
{
    ClearBackground(BLACK);

    // Dark red overlay
    DrawRectangle(
        0, 0,
        GetScreenWidth(),
        GetScreenHeight(),
        Fade(MAROON, 0.45f)
    );

    // Main GTA-inspired text
    drawCentered("WASTED", 130, 90, RED);

    drawCentered(
        "BHAI... RICKSHAW TOH GAYA!",
        250, 28, WHITE
    );

    drawCentered(
        "Final Cash: Rs. " + to_string(cash),
        330, 28, GOLD
    );

    drawCentered(
        "Total Crashes: " + to_string(hits),
        375, 25, LIGHTGRAY
    );

    drawCentered("Press R to RESTART", 455, 26, GREEN);

    drawCentered("Press ENTER for MAIN MENU", 500, 23, WHITE);
}

void drawWorld()
{
    DrawModel(map_model, { 0.0f, 0.0f, 0.0f }, 1.0f, WHITE);
    DrawModelEx(rickshaw_model, { rick_x, road_y, rick_z }, { 0.0f, 1.0f, 0.0f }, heading_deg, { 1.0f, 1.0f, 1.0f }, WHITE);

    int target;

    if (has_passenger)
    {
        target = drop_gate;
    }
    else
    {
        target = pickup_gate;
    }
    if (!has_passenger)
    {
        drawPassenger(gates[target][GX] + 2.0f, gates[target][GZ]);
    }
    Color beaconColor;

    if (has_passenger)
    {
        // 60 per light water colour thats red 
        beaconColor = Fade(RED, 0.6f);
    }
    else
    {
        beaconColor = Fade(GREEN, 0.6f);
    }
    // at respect target 8 feet upward then road 
    DrawCube({ gates[target][GX], road_y + 8.0f, gates[target][GZ] }, 1.0f, 16.0f, 1.0f, beaconColor);
}

// Converts a world position to a minimap pixel position
Vector2 toMiniMap(float wx, float wz, int x0, int y0)
{
    Vector2 p;
    // x0 currentt cooordinates of rickshaw  
    //(wx - map_min_x) * map_scale cals dis of ricj from min point and multiples it with scale converts to 2d
    p.x = x0 + 5 + (wx - map_min_x) * map_scale;
    p.y = y0 + 5 + (wz - map_min_z) * map_scale;
    return p;
}

void drawMiniMap()
{
    int x0 = GetScreenWidth() - MINIMAP_SIZE - 15;
    int y0 = GetScreenHeight() - MINIMAP_SIZE - 15;

    DrawRectangle(x0, y0, MINIMAP_SIZE, MINIMAP_SIZE, Fade(BLACK, 0.55f));
    DrawRectangleLines(x0, y0, MINIMAP_SIZE, MINIMAP_SIZE, WHITE);

    for (int i = 0; i < wall_count; i++)                      // walls
    {
        // creates 2d walls on minimap start and end point
        Vector2 a = toMiniMap(walls[i][AX], walls[i][AZ], x0, y0);
        Vector2 b = toMiniMap(walls[i][BX], walls[i][BZ], x0, y0);
        DrawLineV(a, b, Fade(LIGHTGRAY, 0.6f));
    }

    int target;
    if (has_passenger)
    {
        target = drop_gate;
    }
    else
    {
        target = pickup_gate;
    }
    for (int i = 0; i < gate_count; i++)                      // gates
    {
        Vector2 g = toMiniMap(gates[i][GX], gates[i][GZ], x0, y0);
        if (i == target)
        {
            // cicle smaller bigger depneding on radius
            float pulse = 5.0f + 2.0f * sinf((float)GetTime() * 6.0f);
            Color gateColor;
            if (target == drop_gate)
            {
                gateColor = RED;
            }
            else
            {
                gateColor = GREEN;
            }
            DrawCircleV(g, pulse, gateColor);
        }
        else
        {
            DrawCircleV(g, 3.0f, GRAY);
        }
    }

    Vector2 r = toMiniMap(rick_x, rick_z, x0, y0);            // rickshaw + heading line
    float a = heading_deg * DEG2RAD;
    Vector2 head = { r.x + sin(a) * 9.0f, r.y + cos(a) * 9.0f };
    DrawLineEx(r, head, 2.0f, YELLOW);
    DrawCircleV(r, 4.0f, YELLOW);
}

// Arrow at the top of the screen that points toward the current target
void drawDirectionArrow()
{
    int target;
    if (has_passenger)
    {
        target = drop_gate;
    }
    else
    {
        target = pickup_gate;
    }
    float dx = gates[target][GX] - rick_x;
    float dz = gates[target][GZ] - rick_z;

    float rel = atan2(dx, dz) - heading_deg * DEG2RAD;       // angle relative to where we face
    float cx = GetScreenWidth() / 2.0f;
    float cy = 100.0f;
    Color c;
    if (has_passenger)
    {
        c = RED;
    }
    else
    {
        c = GREEN;
    }

    // direction on screen: up = straight ahead, left = target is on our left
    // represents direction of the vector
    float ux = -sin(rel);
    float uy = -cos(rel);

    Vector2 tail = { cx - ux * 22.0f, cy - uy * 22.0f };
    Vector2 tip = { cx + ux * 35.0f, cy + uy * 35.0f };

    // two short lines going backwards from the tip, rotated +-30 degrees, make the arrow head
    float bx = -ux, by = -uy;
    float cs = cos(0.52f), sn = sin(0.52f);
    Vector2 head1 = { tip.x + (bx * cs - by * sn) * 14.0f, tip.y + (bx * sn + by * cs) * 14.0f };
    Vector2 head2 = { tip.x + (bx * cs + by * sn) * 14.0f, tip.y + (-bx * sn + by * cs) * 14.0f };

    DrawCircle((int)cx, (int)cy, 48.0f, Fade(BLACK, 0.35f));
    DrawLineEx(tail, tip, 6.0f, c);
    DrawLineEx(tip, head1, 6.0f, c);
    DrawLineEx(tip, head2, 6.0f, c);

    int meters = (int)sqrt(dx * dx + dz * dz);
    drawCentered(to_string(meters) + " m", 152, 18, DARKGRAY);
}

void drawHUD()
{
    drawString("Level " + to_string(level) + "/" + to_string(MAX_LEVELS), 10, 10, 20, DARKGRAY);
    drawString("Cash: Rs. " + to_string(cash), 10, 35, 20, DARKGREEN);
    drawString("Deliveries: " + to_string(deliveries) + "/" + to_string(level_target), 10, 60, 20, DARKGRAY);
    Color timeColor;
    if (time_left < 10.0f)
    {
        timeColor = RED;
    }
    else
    {
        timeColor = DARKGRAY;
    }
    drawString("Time: " + to_string((int)time_left), 10, 85, 20, timeColor);
    drawString("Crashes: " + to_string(hits) + " (-Rs. " + to_string(HIT_FINE) + " each)", 10, 110, 20, MAROON);

    int target;
    if (has_passenger)
    {
        target = drop_gate;
    }
    else
    {
        target = pickup_gate;
    }
    if (has_passenger)
    {
        drawString("Drop at: " + to_string(target) + " (RED marker)", 10, 140, 20, DARKGRAY);

        float mood = getPassengerMood(mission_time);
        int fare = getFare(pickup_gate, drop_gate, mission_time);
        drawString("Fare now: Rs. " + to_string(fare), 10, 165, 20, DARKGREEN);

        float t = (mood - MIN_MOOD) / (1.0f - MIN_MOOD);    // 1 = happy, 0 = fed up
        DrawRectangle(10, 192, 200, 14, Fade(BLACK, 0.4f));
        Color patienceColor;
        if (t > 0.5f)
        {
            patienceColor = GREEN;
        }
        else
        {
            patienceColor = ORANGE;
        }
        DrawRectangle(10, 192, (int)(200 * t), 14, patienceColor);
        DrawRectangleLines(10, 192, 200, 14, DARKGRAY);
        drawString("Passenger patience", 10, 210, 16, DARKGRAY);
    }
    else
    {
        drawString("Pick up at: " + to_string(target) + " (GREEN marker)", 10, 140, 20, DARKGRAY);
    }

    drawString("W/S drive + reverse, A/D steer, P pause", 10, GetScreenHeight() - 28, 18, DARKGRAY);
    drawString("Fares: Rs. " + to_string(REWARD_SHORT) + " / " + to_string(REWARD_MEDIUM) + " / " + to_string(REWARD_LONG)
        + " (drops to " + to_string((int)(MIN_MOOD * 100)) + "% if you are slow)", 10, GetScreenHeight() - 52, 16, DARKGRAY);

    drawMiniMap();
    drawDirectionArrow();

    if (hit_flash > 0.0f)
    {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, 0.2f));
        drawCentered("CRASH!  -Rs. " + to_string(HIT_FINE), 260, 40, RED);
    }
}

void drawHighScores(int startY)
{
    drawCentered("HIGH SCORES", startY, 24, DARKBLUE);
    for (int i = 0; i < MAX_SCORES; i++)
    {
        string row = to_string(i + 1) + ".  " + high_names[i] + "   Rs. " + to_string(high_scores[i]);
        drawCentered(row, startY + 32 + i * 26, 22, BLACK);
    }
}

void drawStatsScreen()
{
    drawCentered("LIFETIME STATS", 70, 42, DARKGREEN);

    int avg = 0;
    if (stats[STAT_DELIVERIES] > 0)
    {
        avg = stats[STAT_TRIP_TIME] / stats[STAT_DELIVERIES];
    }

    drawCentered("Games played: " + to_string(stats[STAT_GAMES]), 170, 28, BLACK);
    drawCentered("Total cash earned: Rs. " + to_string(stats[STAT_CASH]), 215, 28, BLACK);
    drawCentered("Total deliveries: " + to_string(stats[STAT_DELIVERIES]), 260, 28, BLACK);
    drawCentered("Best single trip: Rs. " + to_string(stats[STAT_BEST_TRIP]), 305, 28, BLACK);
    drawCentered("Average delivery time: " + to_string(avg) + " s", 350, 28, BLACK);
    drawCentered("Press ENTER to go back", 470, 24, DARKGRAY);
}


//                                MAIN

int main()
{
    InitWindow(1000, 600, "Rickshaw Rush: Lahore");
    SetTargetFPS(60);
    SetRandomSeed((unsigned int)time(nullptr));
    // Loads the main menu background image.
    menuBackground = LoadTexture((DATA_DIR + "images/main_menu.png").c_str());

    bool mapDataLoaded = loadMapData();
    bool wallsLoaded = loadWalls();
    bool modelsLoadedOK = loadModels();
    if (mapDataLoaded)
    {
        buildGateDistances();
        computeMapBounds();
    }
    loadHighScores(high_scores, high_names);
    loadStats(stats);

    Camera3D camera = { 0 };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    snapCamera(camera);

    int state = menu;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // ---------- update ----------
        if (state == menu)
        {
            if ((buttonClicked(playButton) || IsKeyPressed(KEY_ENTER)) && mapDataLoaded && modelsLoadedOK)
            {
                startNewRun();
                snapCamera(camera);
                state = play;
            }
            else if (buttonClicked(statsButton) || IsKeyPressed(KEY_T))
            {
                state = stats_state;
            }
            else if (buttonClicked(settingsButton))
            {
                state = settings;
            }
            else if (buttonClicked(quitButton) || IsKeyPressed(KEY_ESCAPE))
            {
                break;
            }
        }
        else if (state == settings)
        {
            // Select a setting to adjust.
            if (IsKeyPressed(KEY_UP))
            {
                settings_selection--;
                if (settings_selection < 0) settings_selection = 3;
            }
            else if (IsKeyPressed(KEY_DOWN))
            {
                settings_selection++;
                if (settings_selection > 3) settings_selection = 0;
            }

            // Adjust the selected setting.
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT))
            {
                float change = 0.1f;
                if (IsKeyPressed(KEY_LEFT)) change = -0.1f;

                if (settings_selection == 0)
                {
                    setting_max_speed += change;
                    if (setting_max_speed < 0.5f) setting_max_speed = 0.5f;
                    if (setting_max_speed > 1.5f) setting_max_speed = 1.5f;
                }
                else if (settings_selection == 1)
                {
                    setting_acceleration += change;
                    if (setting_acceleration < 0.5f) setting_acceleration = 0.5f;
                    if (setting_acceleration > 1.5f) setting_acceleration = 1.5f;
                }
                else if (settings_selection == 2)
                {
                    setting_braking += change;
                    if (setting_braking < 0.5f) setting_braking = 0.5f;
                    if (setting_braking > 1.5f) setting_braking = 1.5f;
                }
                else if (settings_selection == 3)
                {
                    setting_steering += change;
                    if (setting_steering < 0.5f) setting_steering = 0.5f;
                    if (setting_steering > 1.5f) setting_steering = 1.5f;
                }
            }

            // Restore default driving settings.
            if (IsKeyPressed(KEY_R))
            {
                setting_max_speed = 1.0f;
                setting_acceleration = 1.0f;
                setting_braking = 1.0f;
                setting_steering = 1.0f;
            }

            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER))
            {
                state = menu;
            }
        }
        else if (state == stats_state)
        {
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_T))
            {
                state = menu;
            }
        }
        else if (state == play)
        {
            if (IsKeyPressed(KEY_P))
            {
                state = pause;
            }
            else
            {
                updateGame(dt);

                if (level_done)
                {
                    if (level < max_levels)
                    {
                        state = level_compl;
                    }
                    else
                    {
                        finishRun(state, true);
                    }
                }
                else if (time_left <= 0.0f) finishRun(state, false);
            }
            followCamera(camera, dt);
        }
        else if (state == pause)
        {
            if (IsKeyPressed(KEY_P))
            {
                state = play;
            }
            else if (IsKeyPressed(KEY_M))
            {
                state = menu;
            }
        }
        else if (state == level_compl)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                startLevel(level + 1);
                snapCamera(camera);
                state = play;
            }
        }
        else if (state == name)
        {
            int ch = GetCharPressed();
            while (ch > 0)
            {
                bool isLetter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
                bool isDigit = (ch >= '0' && ch <= '9');
                if ((isLetter || isDigit) && (int)player_name.size() < NAME_LEN)
                    player_name += (char)ch;
                ch = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !player_name.empty())
                player_name.erase(player_name.size() - 1, 1);

            if (IsKeyPressed(KEY_ENTER))
            {
                if (player_name.empty()) player_name = "Driver";
                addHighScore(high_scores, high_names, cash, player_name);
                saveHighScores(high_scores, high_names);
                state = over;
            }
        }
        else if (state == over)
        {
            if (IsKeyPressed(KEY_R))
            {
                startNewRun();
                snapCamera(camera);
                state = play;
            }
            else if (IsKeyPressed(KEY_ENTER))
            {
                state = menu;
            }
        }

        // ---------- draw ----------
        BeginDrawing();
        ClearBackground(SKYBLUE);

        if (state == menu)
        {
            drawMainMenu(modelsLoadedOK);
            if (!mapDataLoaded)
            {
                DrawRectangle(10, 50, 480, 35, Fade(BLACK, 0.7f));
                DrawText("Map data could not load!", 20, 57, 20, RED);
            }
            if (!wallsLoaded)
            {
                DrawRectangle(10, 90, 480, 35, Fade(BLACK, 0.7f));
                DrawText("Warning: collision walls were not loaded", 20, 97, 18, MAROON);
            }
        }
        else if (state == stats_state)
        {
            drawStatsScreen();
        }
        else if (state == play || state == pause || state == level_compl)
        {
            BeginMode3D(camera);
            drawWorld();
            EndMode3D();
            drawHUD();

            if (state == pause)
            {
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.55f));
                drawCentered("PAUSED", 220, 56, WHITE);
                drawCentered("P = resume    M = quit to menu", 300, 24, LIGHTGRAY);
            }
            else if (state == level_compl)
            {
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.55f));
                drawCentered("LEVEL " + to_string(level) + " COMPLETE!", 190, 48, GREEN);
                drawCentered("Cash so far: Rs. " + to_string(cash), 260, 28, WHITE);
                drawCentered("Next: level " + to_string(level + 1) + " - press ENTER", 310, 26, LIGHTGRAY);
            }
        }
        else if (state == name)
        {
            if (run_won)
            {
                drawCentered("MISSION COMPLETE!", 90, 46, GREEN);
            }
            else
            {
                drawCentered("TIME'S UP!", 90, 46, RED);
            }
            drawCentered("New high score: Rs. " + to_string(cash), 170, 30, BLACK);
            drawCentered("Type your name and press ENTER", 230, 24, DARKGRAY);

            string shown = player_name;
            if (((int)(GetTime() * 2.0)) % 2 == 0) shown += "_";    // blinking cursor
            drawCentered(shown, 285, 40, DARKBLUE);
        }
        else if (state == settings)
        {
            drawSettingsScreen();
        }
        else if (state == over)
        {
            if (run_won)
            {
                ClearBackground(DARKGREEN);
                drawCentered("MISSION COMPLETE!", 130, 55, GOLD);
                drawCentered("Final Cash: Rs. " + to_string(cash), 250, 30, WHITE);
                drawCentered("Press ENTER for menu", 450, 25, WHITE);
            }
            else
            {
                drawWastedScreen();
            }
        }

        EndDrawing();
    }

    unloadModels();
    if (menuBackground.id > 0)
    {
        UnloadTexture(menuBackground);
    }
    CloseWindow();
    return 0;
}