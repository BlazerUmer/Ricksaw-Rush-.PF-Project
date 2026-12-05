//starting our project!!
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <cmath>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;
#define GetScreenWidth() 1000
#define GetScreenHeight() 600
//assests is file where all models are stored it the intial positon from which files are accessed 
//
const string DATA_DIR = string(GetApplicationDirectory()) + "assets/";
//--------------MAXIMUM VALUES--------------------------
//===========================================================================
const int max_gates = 8;                //total pickup and drop stops 
const int max_walls = 400;              //total walls 
const int max_levels = 3;
const int name_length = 10;              //max name of user lenght is 10 
const int max_stat = 5;           //stat board where max 5 names allowed 
const int max_score = max_stat;
//==================================================================================
// --------------STAT TABEL CONTENT
//======================================================================================
const int game_index = 0, cash_index = 1, best_trip_index = 2, deleveries_index = 3, trip_time_index = 4; //indexes value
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
#define PICKUP_BONUS_TIME pickup_bonus_time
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
//total states of game 
const int menu = 0, play = 1, pause = 2, level_compl = 3;
const int name = 4, over = 5, stats_state = 6, settings = 7;
//============================================================================
//driving
const float forw = 14.0f;
const float brake = 25.0f;
const float back = 8.0f;
const float max_accel = 6.0f;         //max speed moving backwards or else keep moving back
const float fric = 8.0f;            //fric as if stops moving comes to rest after time
const float steer_speed = 100.0f;
//ROAD WIDTH TUNING: smaller rick_rad = collision walls sit further back = wider road
//(was 1.75f). Don't go much below ~1.1 or the rickshaw body will visibly clip into houses.
const float rick_rad = 1.25f;         //so that rick block and wall block 
//fraction of each wall's exported thickness that actually blocks the rickshaw
//(1.0 = full thickness like before, smaller = walls pushed back further = wider road)
const float wall_thickness_scale = 0.6f;
//dont collide result in collision x 
//distance to maintained fromm x thickness of wall
const float wall = 0.93f;       //7% of speed lost after just scraping or touching the walls //change this for changing collision speed
const float camera_smooth = 8.0f;
const float stop_rad = 8.0f;         //close to stop radius that it considers pickup or drop
//--- money and time
const float short_dis = 250.0f;
const float medium_dis = 500.0f;
const int reward_short = 200;
const int reward_medium = 400;
const int reward_long = 700;
const float pickup_bonus_time = 10.0f;      //extra time added when picking up a passenger
const float bonus_time = 40.0f;           //extra time added on delivery
//wait_time: the fare shrinks the longer the passenger rides(rickshaw takes longer to deliver)
const float wait_time = 60.0f;        //seconds until the passenger is at minimum mood
const float fare_reduction = 0.5f;              //fare never drops below 50%
// crash penalty (tuned so minor scrapes don't trigger crashes too often)
const float min_hit_speed = 10.0f;        //slower bumps and scrapes are not counted as crashes
const int fine = 20;
const float max_hit = 2.0f;           //at most one crash fine every 2 seconds
//minimap
const int MINIMAP_SIZE = 170;
const float MINIMAP_ZOOM = 0.85f;
//=====================================DATA==============================
//-- map ----
float gates[max_gates][2];                  //[gate index ][gx and  gz ]
float pickup_spots[max_gates][2];           //open road spot infront of each gate
//default time for each level increased by 10s: 130, 120, 110
const float default_time[max_levels] = { 130.0f, 120.0f, 110.0f };
//number of passengers with wach level increases with level 
const int default_target[max_levels] = { 3, 4, 5 };
//max speed increases as delevires increases with levels
const float default_max_speed[max_levels] = { 20.0f, 22.0f, 24.0f };
string gate_name[max_gates];                //each gate has a name
int gate_count = 0;
float gateDist[max_gates][max_gates];       //distance between every pair of gates
// from other gate 
float walls[max_walls][5];                  //[wall][ax,az ,bx,bz, thick]
int wall_count = 0;
const float wall_pushback = 0.0f;           //disabled; wall geometry is tuned directly in Blender/collision_walls.txt
//- road centre line dashes (centerline_dashes.txt: DASH x y z yaw length) ----
const int max_dashes = 1500;
float dashes[max_dashes][4];                //x, z, yaw (degrees), length
int dash_count = 0;
float dash_y = 0.37f;                       //height the dashes are drawn at (just above the road)
bool has_pickup[max_gates];                 //true when map_data.txt gave this gate its own pickup spot

float road_y = 0.5f;      //slighlty above models so that it doesnt get sinked in models               
float start_x = 0.0f;
float start_z = 0.0f;
float start_heading = 0.0f;
float heading_deg = 0.0f;
float direction = 0.0f;                  //direction from where it starts 
// minimap scaling 
float min_map_x = 0.0f, min_map_z = 0.0f;
float map_scale = 1.0f;      //zoom factor as zoomed out 
//---- models 
Model map_model = { 0 };
Model rickshaw_model = { 0 };
Model passenger_model = { 0 };
const int max_passenger_groups = 16;
int passenger_group_id[64];
int passenger_group_count = 0;

//-- sounds ----
Sound uiClickSound = { 0 };
bool uiClickLoaded = false;

Sound pickupSound = { 0 };
bool pickupSoundLoaded = false;

Sound levelCompleteSound = { 0 };
bool levelCompleteSoundLoaded = false;

Sound engineSound = { 0 };
bool engineSoundLoaded = false;

Sound crashSound = { 0 };
bool crashSoundLoaded = false;

//--- skid marks (simple plain arrays) ----
const int max_skids = 600;
float skid_x1[max_skids];
float skid_z1[max_skids];
float skid_x2[max_skids];
float skid_z2[max_skids];
float skid_alpha[max_skids];
int skid_index = 0;
int skid_count = 0;
bool has_prev_skid = false;
float prev_lx = 0.0f, prev_lz = 0.0f;
float prev_rx = 0.0f, prev_rz = 0.0f;
const float wheel_track_half = 0.95f;
const float wheel_rear_offset = -0.85f;

//--- simple fog + tree trasparency shader
Shader fog_shader = { 0 };
int fog_cam_loc = -1;
int fog_color_loc = -1;
int fog_start_loc = -1;
int fog_end_loc = -1;
float fog_start = 45.0f;        //distnce where fog begins
float fog_end = 160.0f;         //distnce where objects fade completly into fog
float fog_color[4] = { 0.82f, 0.85f, 0.88f, 1.0f };
Color sky_fog_color = { 209, 217, 224, 255 };
//---main menu
Texture2D menuBackground = { 0 };
//---Menu buttons (shifted down slightly on 1000x600 screen)
Rectangle playButton = { 370, 244, 260, 76 };
Rectangle statsButton = { 370, 340, 260, 60 };
Rectangle settingsButton = { 370, 420, 260, 60 };
Rectangle quitButton = { 370, 500, 260, 60 };
//---Pause menu buttons (centered on 1000x600 screen)
Rectangle continueButton = { 370, 270, 260, 65 };
Rectangle pauseMainMenuButton = { 370, 355, 260, 65 };
//-- rickshaw ----
float rick_x = 0.0f;
float rick_z = 0.0f;
float start_direction = 0.0f;
float speed = 0.0f;
//-- level settings ----
int level = 1;
float level_time = 130.0f;
int level_target = 3;
float level_max_speed = 20.0f;
//Adjustable driving and audio settings (changed from the Settings screen).
float setting_max_speed = 1.0f;
float setting_acceleration = 1.0f;
float setting_braking = 1.0f;
float setting_steering = 1.0f;
float setting_volume = 1.0f;
int settings_selection = 0;
//-- mission ----
int pickup_gate = 0;
int drop_gate = 1;
int last_stop_gate = -1;            //tracks the previous stop so stops don't repeat back-to-back
bool has_passenger = false;
int passenger_mesh = 0;             //passenger group index to choose random
int cash = 0;
float time_left = 130.0f;
float mission_time = 0.0f;                  //seconds since the current passenger got in
int deliveries = 0;                         //deliveries in this level
bool level_done = false;
//--- crash tracking 
int hits = 0;
float hit_cooldown = 0.0f;
float hit_flash = 0.0f;
//-- run statistics
int run_deliveries = 0;
int run_best_trip = 0;
float run_trip_time = 0.0f;
bool run_won = false;
//--- saved data 
int high_scores[MAX_SCORES];
string high_names[MAX_SCORES];
int stats[STAT_COUNT];
string player_name = "";                      //PLAYER NAME
//=================== SMALL FUNCTIONS =======================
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
    if (gate_count <= 1) return 0;
    int selected;
    do
    {
        selected = GetRandomValue(0, gate_count - 1);
    } while (selected == excludedGate);
    return selected;
}

//Picks a random gate avoiding both the active stop and the immediately preceding stop
int pickNextGate(int avoidPrimary, int avoidPrevious)
{
    if (gate_count <= 1) return 0;
    if (gate_count == 2)
    {
        return (avoidPrimary == 0) ? 1 : 0;
    }

    int selected;
    do
    {
        selected = GetRandomValue(0, gate_count - 1);
    } while (selected == avoidPrimary || selected == avoidPrevious);
    return selected;
}
//=====sounds====
void loadUISounds()
{
    string clickPath = DATA_DIR + "sounds/button_click.wav";
    if (!fileExists(clickPath)) clickPath = DATA_DIR + "sounds/button_click.ogg";
    if (fileExists(clickPath))
    {
        uiClickSound = LoadSound(clickPath.c_str());
        uiClickLoaded = (uiClickSound.frameCount > 0);
    }

    string pickupPath = DATA_DIR + "sounds/passenger_pickup.ogg";
    if (fileExists(pickupPath))
    {
        pickupSound = LoadSound(pickupPath.c_str());
        pickupSoundLoaded = (pickupSound.frameCount > 0);
    }

    string levelPath = DATA_DIR + "sounds/level_complete.mp3";
    if (fileExists(levelPath))
    {
        levelCompleteSound = LoadSound(levelPath.c_str());
        levelCompleteSoundLoaded = (levelCompleteSound.frameCount > 0);
    }

    string enginePath = DATA_DIR + "sounds/rickshaw_engine.mp3";
    if (fileExists(enginePath))
    {
        engineSound = LoadSound(enginePath.c_str());
        engineSoundLoaded = (engineSound.frameCount > 0);
    }

    string crashPath = DATA_DIR + "sounds/crash.ogg";
    if (fileExists(crashPath))
    {
        crashSound = LoadSound(crashPath.c_str());
        crashSoundLoaded = (crashSound.frameCount > 0);
    }

    SetMasterVolume(setting_volume);
}

//==unloading sounds
void unloadUISounds()
{
    if (uiClickLoaded)
    {
        UnloadSound(uiClickSound);
        uiClickLoaded = false;
    }
    if (pickupSoundLoaded)
    {
        UnloadSound(pickupSound);
        pickupSoundLoaded = false;
    }
    if (levelCompleteSoundLoaded)
    {
        UnloadSound(levelCompleteSound);
        levelCompleteSoundLoaded = false;
    }
    if (engineSoundLoaded)
    {
        StopSound(engineSound);
        UnloadSound(engineSound);
        engineSoundLoaded = false;
    }
    if (crashSoundLoaded)
    {
        UnloadSound(crashSound);
        crashSoundLoaded = false;
    }
}

void playButtonClick()
{
    if (uiClickLoaded)
    {
        PlaySound(uiClickSound);
    }
}

void playPickupSound()
{
    if (pickupSoundLoaded)
    {
        PlaySound(pickupSound);
    }
}

void playLevelCompleteSound()
{
    if (levelCompleteSoundLoaded)
    {
        PlaySound(levelCompleteSound);
    }
}

void playCrashSound()
{
    if (crashSoundLoaded)
    {
        PlaySound(crashSound);
    }
}

//engine sound so it works coorectly
//uses speed as an indicator to play correct sound clip
void updateEngineSound(bool active)
{
    if (!engineSoundLoaded) return;

    if (!active)
    {
        if (IsSoundPlaying(engineSound))
        {
            StopSound(engineSound);
        }
        return;
    }

    if (!IsSoundPlaying(engineSound))
    {
        PlaySound(engineSound);
    }

    float maxSpd = level_max_speed * setting_max_speed;
    if (maxSpd < 1.0f) maxSpd = 1.0f;

    float speedRatio = fabs(speed) / maxSpd;
    if (speedRatio > 1.0f) speedRatio = 1.0f;

    bool accelerating = IsKeyDown(KEY_W) || (IsKeyDown(KEY_S) && speed <= 0.1f);
    bool braking = (speed > 0.5f && IsKeyDown(KEY_S));

    float pitch = 0.72f + speedRatio * 0.78f;
    if (accelerating) pitch += 0.14f;
    if (braking) pitch -= 0.14f;
    if (pitch < 0.55f) pitch = 0.55f;
    if (pitch > 1.80f) pitch = 1.80f;

    float volume = 0.18f + speedRatio * 0.52f;
    if (accelerating) volume += 0.15f;
    if (braking) volume -= 0.08f;
    if (volume < 0.12f) volume = 0.12f;
    if (volume > 0.90f) volume = 0.90f;

    SetSoundPitch(engineSound, pitch);
    SetSoundVolume(engineSound, volume);
}


//============FILE LOADING========
//-----map 
bool loadMapData()
{
    ifstream file(DATA_DIR + "map_data.txt");
    if (!file.is_open())
    {
        return false;               //checks either file opens or not if not func closes
    }

    gate_count = 0;
    bool haveRoadY = false;
    float startY = road_y;
    string line;
    while (getline(file, line))             //reads each lin frm accesed file
    {
        if (line.empty() || line[0] == '#')
        {
            continue;                  //used to skip empty and commented lines or will try to process those 
        }
        istringstream words(line);      //reads the line as for input  and given to words
        string tag;
        if (words >> tag)       //it also for to check either succfully text read
            //extracted text passed down to tag 
        {
            if (tag == "ROAD_Y")
            {
                words >> road_y;        // reads next value stored as word from respetive line
                // and stores in variable
                haveRoadY = true;           // records road height found
            }
            else if (tag == "RICKSHAW_START")
            {
                string headingText;             //direction like north,south etc
                //stores multiple values as stored as spaces or words in .txt file
                words >> start_x >> startY >> start_z >> headingText >> start_heading;
            }
            //its the gate information their cordinates and stores them in respective 
            //arrays 
            else if (tag == "GATE" && gate_count < MAX_GATES)
            {
                float gy;
                words >> gate_name[gate_count] >> gates[gate_count][GX] >> gy >> gates[gate_count][GZ];
                pickup_spots[gate_count][GX] = gates[gate_count][GX];
                pickup_spots[gate_count][GZ] = gates[gate_count][GZ];
                has_pickup[gate_count] = false;
                gate_count++;
            }
            //PICKUP <gate name> x y z : the spot on the road in FRONT of the gate where passengers wait / get dropped
            else if (tag == "PICKUP")
            {
                string pname;
                float ppx, ppy, ppz;
                if (words >> pname >> ppx >> ppy >> ppz)
                {
                    for (int g = 0; g < gate_count; g++)
                    {
                        if (gate_name[g] == pname)
                        {
                            pickup_spots[g][GX] = ppx;
                            pickup_spots[g][GZ] = ppz;
                            has_pickup[g] = true;
                        }
                    }
                }
            }
        }


    }
    file.close();
    return gate_count >= 2;

}

void pushWallsBack(float amount)
{
    (void)amount;
}

//---collisons walls 
bool loadWalls()
{
    ifstream file(DATA_DIR + "collision_walls.txt");
    if (file.is_open())
    {

        file >> wall_count;     //reads total walls and give to wall_count
        if (wall_count > max_walls)
        {
            wall_count = max_walls;     //ede case if wall count greater written in txt
        }

        bool ok = true;
        for (int i = 0; i < wall_count && ok; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (!(file >> walls[i][j]))
                {
                    wall_count = i;                   //if doesnt contain value it to rturned as false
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
//TIME 130
//DELIVERIES 3
//MAX_SPEED 20
//--- road centre line dashes (centerline_dashes.txt: DASH x y z yaw length)
bool loadDashes()
{
    ifstream file(DATA_DIR + "centerline_dashes.txt");
    if (!file.is_open())
    {
        return false;
    }
    dash_count = 0;
    string line;
    while (getline(file, line) && dash_count < max_dashes)
    {
        istringstream words(line);
        string tag;
        float x, y, z, yaw, len;
        if ((words >> tag >> x >> y >> z >> yaw >> len) && tag == "DASH")
        {
            dashes[dash_count][0] = x;
            dashes[dash_count][1] = z;
            dashes[dash_count][2] = yaw;
            dashes[dash_count][3] = len;
            dash_y = y;
            dash_count++;
        }
    }
    return dash_count > 0;
}

bool loadLevel(int n)
{
    //selects level acording to array index
    level_time = default_time[n - 1];      //as from 0 to n and n from 1 to n 
    level_target = default_target[n - 1];
    level_max_speed = default_max_speed[n - 1];
    //converts to_string(n) number n in to string i.e one
    ifstream file(DATA_DIR + "level" + to_string(n) + ".txt");
    if (file.is_open())
    {
        string line;
        while (getline(file, line))     //gets a single line by line from file
        {
            if (line.empty() || line[0] == '#')
            {
                continue;
            }
            istringstream words(line);  //gets word from line 
            string tag;
            if ((words >> tag))  //if word  doent get a tag  loop continue 
            {
                //according to tag assigns value to each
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
//kind of complex. it is distance based linear fog
//and uses GLSL  Version 330 which is used for shaders
//simple shader for distnce fog + cutting out trasparent tree leaf edges
void setupFogShader()
{
    //basically looks at how far pixels are from camera and blends them together into grey fog
    //Vertex shader: moves each 3D vertex to screen space and passes world position to fragment shader
    const char* vertCode =
        "#version 330\n"
        "in vec3 vertexPosition;\n"
        "in vec2 vertexTexCoord;\n"
        "in vec4 vertexColor;\n"
        "uniform mat4 mvp;\n"
        "uniform mat4 matModel;\n"
        "out vec3 worldPos;\n"
        "out vec2 fragTexCoord;\n"
        "out vec4 fragColor;\n"
        "void main()\n"
        "{\n"
        "    worldPos = vec3(matModel * vec4(vertexPosition, 1.0));\n"//actual 3d position on map
        "    fragTexCoord = vertexTexCoord;\n"
        "    fragColor = vertexColor;\n"
        "    gl_Position = mvp * vec4(vertexPosition, 1.0);\n"
        "}\n";
    //fragment shader: runs per pixel to cut out transparent edges and blend distant pixels into fog
    const char* fragCode =
        "#version 330\n"
        "in vec3 worldPos;\n"
        "in vec2 fragTexCoord;\n"
        "in vec4 fragColor;\n"
        "uniform sampler2D texture0;\n"
        "uniform vec4 colDiffuse;\n"
        "uniform vec3 camPos;\n"
        "uniform vec4 fogColor;\n"
        "uniform float fogStart;\n"
        "uniform float fogEnd;\n"
        "out vec4 finalColor;\n"
        "void main()\n"
        "{\n"
        "    vec4 texel = texture(texture0, fragTexCoord);\n"
        "    if (texel.a < 0.5) discard;\n"
        "    vec4 base = texel * colDiffuse * fragColor;\n"
        "    float dist = distance(camPos, worldPos);\n"    //how far this pixel is from the camera
        "    float fogFactor = clamp((dist - fogStart) / (fogEnd - fogStart), 0.0, 1.0);\n"
        "    finalColor = mix(base, fogColor, fogFactor);\n"
        "}\n";

    fog_shader = LoadShaderFromMemory(vertCode, fragCode);
    if (fog_shader.id > 0)
    {
        fog_cam_loc = GetShaderLocation(fog_shader, "camPos");
        fog_color_loc = GetShaderLocation(fog_shader, "fogColor");
        fog_start_loc = GetShaderLocation(fog_shader, "fogStart");
        fog_end_loc = GetShaderLocation(fog_shader, "fogEnd");

        //send constant fog settings once
        SetShaderValue(fog_shader, fog_color_loc, fog_color, SHADER_UNIFORM_VEC4);
        SetShaderValue(fog_shader, fog_start_loc, &fog_start, SHADER_UNIFORM_FLOAT);
        SetShaderValue(fog_shader, fog_end_loc, &fog_end, SHADER_UNIFORM_FLOAT);

        //attach fog shadr to all materials on map, rickshaw and passengers
        for (int i = 0; i < map_model.materialCount; i++)
        {
            map_model.materials[i].shader = fog_shader;
        }
        for (int i = 0; i < rickshaw_model.materialCount; i++)
        {
            rickshaw_model.materials[i].shader = fog_shader;
        }
        for (int i = 0; i < passenger_model.materialCount; i++)
        {
            passenger_model.materials[i].shader = fog_shader;
        }
    }
}

//load 3d models 
bool loadModels()
{
    string mapPath = DATA_DIR + "rickshaw_map.glb";
    string rickshawPath = DATA_DIR + "rickshaw_main.glb";
    string passengerPath = DATA_DIR + "passengers.glb";

    if (!fileExists(mapPath) || !fileExists(rickshawPath) || !fileExists(passengerPath))
    {
        return false;   //an edge case where paths are not present 
    }

    map_model = LoadModel(mapPath.c_str());
    rickshaw_model = LoadModel(rickshawPath.c_str());
    passenger_model = LoadModel(passengerPath.c_str());

    //A single passenger in Blender can have separate meshes (head, shirt, pants).
    //Group meshes that overlap on the ground (XZ) so one person stays together as one unit.
    int count = passenger_model.meshCount;

    if (count > 64) count = 64;

    BoundingBox boxes[64];
    BoundingBox groupBoxes[max_passenger_groups];
    passenger_group_count = 0;

    for (int m = 0; m < count; m++)
    {
        //find the horizontal center (X, Z) of this mesh
        boxes[m] = GetMeshBoundingBox(passenger_model.meshes[m]);
        float cx = (boxes[m].min.x + boxes[m].max.x) * 0.5f;
        float cz = (boxes[m].min.z + boxes[m].max.z) * 0.5f;

        int assigned = -1;
        for (int g = 0; g < passenger_group_count; g++)
        {
            float padX = (groupBoxes[g].max.x - groupBoxes[g].min.x) * 0.35f + 0.15f;
            float padZ = (groupBoxes[g].max.z - groupBoxes[g].min.z) * 0.35f + 0.15f;
            if (cx >= groupBoxes[g].min.x - padX && cx <= groupBoxes[g].max.x + padX &&
                cz >= groupBoxes[g].min.z - padZ && cz <= groupBoxes[g].max.z + padZ)
            {
                assigned = g;
                break;
            }
        }

        if (assigned == -1 && passenger_group_count < max_passenger_groups)
        {
            assigned = passenger_group_count++;
            groupBoxes[assigned] = boxes[m];
        }
        //expand the character's combined bounding box to include this body part
        else if (assigned != -1)
        {
            if (boxes[m].min.x < groupBoxes[assigned].min.x) groupBoxes[assigned].min.x = boxes[m].min.x;
            if (boxes[m].min.y < groupBoxes[assigned].min.y) groupBoxes[assigned].min.y = boxes[m].min.y;
            if (boxes[m].min.z < groupBoxes[assigned].min.z) groupBoxes[assigned].min.z = boxes[m].min.z;
            if (boxes[m].max.x > groupBoxes[assigned].max.x) groupBoxes[assigned].max.x = boxes[m].max.x;
            if (boxes[m].max.y > groupBoxes[assigned].max.y) groupBoxes[assigned].max.y = boxes[m].max.y;
            if (boxes[m].max.z > groupBoxes[assigned].max.z) groupBoxes[assigned].max.z = boxes[m].max.z;
        }
        passenger_group_id[m] = assigned; //save which character this mesh belongs to
    }

    //normalize each complete character group to 1.75m tall centered at (0, bottom, 0)
    for (int m = 0; m < count; m++)
    {
        int g = passenger_group_id[m];
        if (g < 0) continue;

        float cx = (groupBoxes[g].min.x + groupBoxes[g].max.x) * 0.5f;
        float cz = (groupBoxes[g].min.z + groupBoxes[g].max.z) * 0.5f;
        float minY = groupBoxes[g].min.y;
        float height = groupBoxes[g].max.y - groupBoxes[g].min.y;
        float scale = (height > 0.0001f) ? (1.75f / height) : 1.0f;

        //shift and scale every vertex so all passengers spawn at the exact same size and ground level
        for (int v = 0; v < passenger_model.meshes[m].vertexCount; v++)
        {
            passenger_model.meshes[m].vertices[v * 3 + 0] = (passenger_model.meshes[m].vertices[v * 3 + 0] - cx) * scale;
            passenger_model.meshes[m].vertices[v * 3 + 1] = (passenger_model.meshes[m].vertices[v * 3 + 1] - minY) * scale;
            passenger_model.meshes[m].vertices[v * 3 + 2] = (passenger_model.meshes[m].vertices[v * 3 + 2] - cz) * scale;
        }
        //upload position to gpu
        UpdateMeshBuffer(passenger_model.meshes[m], 0, passenger_model.meshes[m].vertices,
            passenger_model.meshes[m].vertexCount * 3 * sizeof(float), 0);
    }

    setupFogShader();

    return (map_model.meshCount > 0 && rickshaw_model.meshCount > 0 && passenger_model.meshCount > 0);
}
//remove models when no longer required 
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
    if (fog_shader.id > 0)
    {
        UnloadShader(fog_shader);
    }
}
//distance of each gate from other 
void buildGateDistances()
{                                           //it will be later used for 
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

//finds distance from a point to nearest wall so pickup spot stays on open road
float minDistanceToWalls(float px, float pz)
{
    float best = 99999.0f;
    for (int i = 0; i < wall_count; i++)
    {
        float abx = walls[i][BX] - walls[i][AX];
        float abz = walls[i][BZ] - walls[i][AZ];
        float length = abx * abx + abz * abz;
        if (length < 0.0001f)
        {
            continue;
        }
        float t = ((px - walls[i][AX]) * abx + (pz - walls[i][AZ]) * abz) / length;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float closestX = walls[i][AX] + abx * t;
        float closestZ = walls[i][AZ] + abz * t;
        float dx = px - closestX;
        float dz = pz - closestZ;
        float d = sqrt(dx * dx + dz * dz) - walls[i][THICK] * 0.5f;
        if (d < best)
        {
            best = d;
        }
    }
    return best;
}

//checks if segment between gate and candidate point crosses any wall
bool lineHitsWall(float ax, float az, float bx, float bz)
{
    float dx = bx - ax;
    float dz = bz - az;
    for (int i = 0; i < wall_count; i++)
    {
        float wx = walls[i][BX] - walls[i][AX];
        float wz = walls[i][BZ] - walls[i][AZ];
        float denom = dx * wz - dz * wx;
        if (fabs(denom) < 0.0001f)
        {
            continue;
        }
        float u = ((walls[i][AX] - ax) * wz - (walls[i][AZ] - az) * wx) / denom;
        float v = ((walls[i][AX] - ax) * dz - (walls[i][AZ] - az) * dx) / denom;
        if (u > 0.05f && u < 0.95f && v >= 0.0f && v <= 1.0f)
        {
            return true;
        }
    }
    return false;
}

//places each pickup spot 11m infront of its gate in the clearest open road direction
void computePickupSpots()
{
    for (int g = 0; g < gate_count; g++)
    {
        if (has_pickup[g])
        {
            continue;               //map_data.txt already has the spot in front of this gate
        }
        float gx = gates[g][GX];
        float gz = gates[g][GZ];
        float bestX = gx;
        float bestZ = gz;
        float bestClearance = -99999.0f;

        for (int step = 0; step < 36; step++)
        {
            float ang = (step * 10.0f) * DEG2RAD;
            float cx = gx + sin(ang) * 11.0f;
            float cz = gz + cos(ang) * 11.0f;

            if (lineHitsWall(gx, gz, cx, cz))
            {
                continue;
            }
            float clearance = minDistanceToWalls(cx, cz);
            if (clearance > bestClearance)
            {
                bestClearance = clearance;
                bestX = cx;
                bestZ = cz;
            }
        }
        pickup_spots[g][GX] = bestX;
        pickup_spots[g][GZ] = bestZ;
    }
}
//map bounds to form a minu map 
//uses collision.txt
void computeMapBounds()
{
    // finding  area of each gate 
    float minX = gates[0][GX];
    float maxX = gates[0][GX];
    float minZ = gates[0][GZ];
    float maxZ = gates[0][GZ];
    //finding minimum and maximum value of x and z of complete map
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
    //gets beg and end point of each wall and outer boundary of each wall
    for (int i = 0; i < wall_count; i++)
    {
        for (int end = 0; end < 2; end++)         //end 0 = point A, end 1 = point B
        {
            float wx, wz;

            if (end == 0)               //0 means starting point
            {                           //1 means ending point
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

    float rangeX = maxX - minX;         //maximum width  of minimap
    float rangeZ = maxZ - minZ;         //maximum length of minimap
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
    //map size 10 world unit  small and range 
    map_min_x = minX;
    map_min_z = minZ;
    map_scale = (MINIMAP_SIZE - 10) / range;
}

//-----------------HIGH SCORES AND LIFETIME STATS------------------------------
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
        //Reads player names and scores from the file.
    for (int i = 0; i < MAX_SCORES; i++)
    {
        if (!(file >> names[i] >> scores[i]))
        {
            break;
        }
    }
    file.close();
}
//Saves player names and scores in a file.
void saveHighScores(const int scores[], const string names[])
{
    ofstream file(DATA_DIR + "highscores.txt");
    // Stops if the file cannot be opened.
    if (!file.is_open())
    {
        return;
    }
    //Saves all player names and scores.
    for (int i = 0; i < MAX_SCORES; i++)
    {
        file << names[i] << " " << scores[i] << "\n";
    }
    file.close();
}
//Checks if the new score is good enough for the high-score list.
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

//Adds a new score in the correct position.
void addHighScore(int scores[], string names[], int newScore, const string& newName)
{
    //Starts by assuming the score does not fit.
    int pos = max_score;
    //Finds the correct position for the new score.
    for (int i = 0; i < max_score; i++)
    {
        if (newScore > scores[i])
        {
            pos = i;
            break;
        }
    }
    //stops if the score is not high enough.
    if (pos == max_score)
    {
        return;
    }
    //moves lower scores down to make space.
    for (int i = max_score - 1; i > pos; i--)
    {
        scores[i] = scores[i - 1];
        names[i] = names[i - 1];
    }
    //Places the new player's name and score.
    scores[pos] = newScore;
    names[pos] = newName;
}
//========PLAYER STATS
//Loads saved player statistics from the file.
void loadStats(int s[])
{
    //Starts all statistics at zero.
    for (int i = 0; i < STAT_COUNT; i++)
    {
        s[i] = 0;
    }
    //Opens the statistics file.
    ifstream file(DATA_DIR + "stats.txt");
    //Stops if the file cannot be opened.
    if (!file.is_open())
    {
        return;
    }
    //Reads saved statistics.
    for (int i = 0; i < STAT_COUNT; i++)
    {
        if (!(file >> s[i]))
        {
            break;
        }
    }
    file.close();
}
//Saves player statistics in the file.
void saveStats(const int s[])
{
    ofstream file(DATA_DIR + "stats.txt");

    //Stops if the file cannot be opened.
    if (!file.is_open())
    {
        return;
    }

    //Saves all statistics.
    for (int i = 0; i < STAT_COUNT; i++)
    {
        file << s[i] << "\n";  //writes each val of s into file 
    }

    file.close();
}

//======COLLISION AND MOVEMENT

//Checks if the rickshaw touches a wall and pushes it away.
bool resolveWalls(float w[][5], int count, float& px, float& pz, float& spd)
{
    bool touched = false;

    //Checks every wall.
    for (int i = 0; i < count; i++)
    {
        //Finds the distance between the two ends of the wall.
       //AB = B - A vector
        float abx = w[i][BX] - w[i][AX];      //each wall has diff x a md z point of start and end
        float abz = w[i][BZ] - w[i][AZ];

        float length = abx * abx + abz * abz;

        //Skips the wall if its length is almost zero.
        if (length < 0.0001f)
        {
            continue;
        }

        //project of a point on line segment its dot product 
        //AP · AB = |AP| × |AB| × cos(angle)
        //AND DIVIDING IT BY length gives absolute value of gives
        //ap x cos(angle)

        // it gives us distance from the respective from wall to rickshaw
        float t = ((px - w[i][AX]) * abx + (pz - w[i][AZ]) * abz) / length;

        //Keeps the position between the two ends of the wall and not lets its be mid of it 
        if (t < 0.0f)
        {
            t = 0.0f;           //0 is starting point of wall 
        }

        if (t > 1.0f)
        {
            t = 1.0f;           //1 is end point 
        }

        //gets the closest X and Z positions on the wall
        //A + AB(t) = p(t)
        //finds closest point to clamped wall
        float closestX = w[i][AX] + abx * t;
        float closestZ = w[i][AZ] + abz * t;

        //Finds the dist between the rickshaw and the wall
        float dx = px - closestX;
        float dz = pz - closestZ;
        float distance = sqrt(dx * dx + dz * dz);

        //finds how close the rickshaw can get to the wall
        //(only a fraction of the wall thickness blocks, so the road is wider)
        float minimumDistance = RICKSHAW_RADIUS + w[i][THICK] * 0.5f * wall_thickness_scale;

        //minimum distance from wall otherwise which results in a collision

        //Checking  if the rickshaw is touching the wall
        if (distance < minimumDistance)
        {
            // gives a default direction if distance is almost zero
            if (distance < 0.0001f)
            {
                dx = 1.0f;
                dz = 0.0f;
                distance = 1.0f;
            }

            //how far after rickshaw moves back how much

            float push = minimumDistance - distance;

            //we want direction and pushed how much and move to new position 
            //we r using unit vector formula DIRECTIONX = DX/D where dx is differnce and d is distance
            px += (dx / distance) * push;
            pz += (dz / distance) * push;

            spd *= WALL_DRAG;   //wall scraping speed  loss

            touched = true;
        }
    }

    //a check in  the game if the rickshaw touched a wall
    return touched;
}

//===Keys
//W = accelerate, S = brake or reverse, A/D = steer.
void moveRickshaw(float dt, float maxSpeed,
    float& px, float& pz,
    float& heading, float& spd)
{
    //1. W increases speed.
    if (IsKeyDown(KEY_W))
    {
        spd += accel * setting_acceleration * dt;
    }

    //2. S applies brakes or moves backward.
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

    //3. Reduces speed when neither W nor S is pressed.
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

    //4.Keeps speed within the allowed limits.
    if (spd > maxSpeed)
    {
        spd = maxSpeed;
    }

    if (spd < -max_rev)
    {
        spd = -max_rev;
    }

    //5.Makes speed positive for steering and movement.
    float direction;

    if (spd >= 0.0f)
    {
        direction = 1.0f;
    }
    else
    {
        direction = -1.0f;
    }
    //using physics
    //heading is angle ( Δθ  = ω * t) w = steer_speed * direction ( circular velocity)
    //a increases angle
    //d decreases angle


    //A turns left.

    if (IsKeyDown(KEY_A))
    {
        heading += steer_speed * setting_steering * direction * dt;
    }

    //D turns right.
    if (IsKeyDown(KEY_D))
    {
        heading -= steer_speed * setting_steering * direction * dt;
    }

    //Converts the direction into radians.
    float rad = heading * DEG2RAD;

    //Moves the rickshaw in the direction it is facing

    px += sin(rad) * spd * dt;  //Vx = |v|cosθ   (X2-X1) = Vx * t

    pz += cos(rad) * spd * dt;//Vz = |v|sinθ   (z2-z1) = Vz * t
}


//===-======MISSION LOGIC

//Calculates how happy or unhappy  the passenger is based on which fare 
float getPassengerMood(float elapsed)
{
    float mood = 1.0f;
    mood = mood - (elapsed * 0.008f);   //with time mood dec at 0.008 rate
    if (mood < MIN_MOOD)
    {
        mood = MIN_MOOD;
    }
    return mood;
}

//Calculates the money earned from a passenger depending on distance 
int getFare(int from, int to, float elapsed)
{
    //Gets the distance between the two gates
    float d = gateDist[from][to];

    int base = reward_long;

    //Selects the reward according to trip distance
    if (d < SHORT_TRIP)
    {
        base = REWARD_SHORT;
    }
    else if (d < MEDIUM_TRIP)
    {
        base = REWARD_MEDIUM;
    }

    //Reduces the reward if the passenger mood is bad
    return (int)(base * getPassengerMood(elapsed));
}

//Selects a random passenger group
void pickRandomPassenger()
{
    if (passenger_group_count > 0)
    {
        passenger_mesh = GetRandomValue(0, passenger_group_count - 1);
    }
}

//Resets everything and prepares a new level
void startLevel(int n)
{
    level = n;

    //Loads the level map and settings
    loadLevel(n);

    //Places the rickshaw at its starting position
    rick_x = start_x;
    rick_z = start_z;
    heading_deg = start_heading;
    speed = 0.0f;

    //Resets skid marks for the new level
    skid_index = 0;
    skid_count = 0;
    has_prev_skid = false;

    //Resets level time and mission information
    time_left = level_time;
    mission_time = 0.0f;
    deliveries = 0;

    //Starts without a passenger
    has_passenger = false;

    //Marks the level as not completed
    level_done = false;

    //Resets collision effects
    hit_cooldown = 0.0f;
    hit_flash = 0.0f;

    //Selects pickup and drop-off gates without immediate back-to-back repeats
    last_stop_gate = -1;
    pickup_gate = randomGateExcept(-1);
    drop_gate = pickNextGate(pickup_gate, last_stop_gate);

    //Selects a random passenger
    pickRandomPassenger();
}

//Starts a completely new game.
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

//Handles passenger pickup and drop-off
void updatePassenger(float dt, float px, float pz)
{
    //Counts time while carrying a passenger
    if (has_passenger)
    {
        mission_time += dt;         //when new passenger previous time + new time for mission
    }

    //Selects the target pickup or drop spot
    int target;
    float targetX;
    float targetZ;

    //if passngger then to respective gate as gate either pickup or dropup
    if (has_passenger)
    {
        target = drop_gate;
        targetX = pickup_spots[target][GX];
        targetZ = pickup_spots[target][GZ];
    }
    else
    {
        target = pickup_gate;
        targetX = pickup_spots[target][GX];
        targetZ = pickup_spots[target][GZ];
    }

    //Checks if the rickshaw has reached the target pickup or drop spot
    //there is a imaginary circle around target at which rickshaw comes it interacts drops or pickups

    if (distanceSquared(px, pz, targetX, targetZ) < STOP_RADIUS * STOP_RADIUS)
    {
        //Picks up a passenger if there is none
        if (!has_passenger)
        {                                   //no passenger and picks up a passenger
            has_passenger = true;
            mission_time = 0.0f;
            time_left += PICKUP_BONUS_TIME;
            last_stop_gate = pickup_gate;
            playPickupSound();

            //Selects a drop-off gate that isn't the pickup gate or the previous stop
            drop_gate = pickNextGate(pickup_gate, last_stop_gate);
        }
        else
        {                               //there is a passneger and you caryy further ops

            //Calculates money earned from the trip
            int fare = getFare(pickup_gate, drop_gate, mission_time);
            //Adds money and extra time
            //new passenger and time left adds to time left
            cash += fare;
            time_left += BONUS_TIME;

            //Updates delivery records

            deliveries++;
            run_deliveries++;      //total deliveries of the game  
            run_trip_time += mission_time;      //total trips time

            //Saves the best trip reward

            if (fare > run_best_trip)
            {
                run_best_trip = fare;
            }

            //Removes the passenger

            has_passenger = false;
            mission_time = 0.0f;
            last_stop_gate = drop_gate;

            //Checks if the level is completed

            if (deliveries >= level_target)
            {
                level_done = true;
            }

            //Selects the next pickup gate without repeating the drop-off or previous stop
            pickup_gate = pickNextGate(drop_gate, last_stop_gate);
            pickRandomPassenger();
        }
    }
}
//dont know why but added skid marks


void addSkidLine(float x1, float z1, float x2, float z2, float alpha)
{
    skid_x1[skid_index] = x1;
    skid_z1[skid_index] = z1;
    skid_x2[skid_index] = x2;
    skid_z2[skid_index] = z2;
    skid_alpha[skid_index] = alpha;

    skid_index = (skid_index + 1) % max_skids;
    if (skid_count < max_skids) skid_count++;
}

//skid marks when player turns in fast speed
void updateSkidMarks(float dt)
{
    for (int i = 0; i < skid_count; i++)
    {
        skid_alpha[i] -= dt * 0.08f;
        if (skid_alpha[i] < 0.0f) skid_alpha[i] = 0.0f;
    }

    float absSpd = fabs(speed);
    bool brakingHard = (speed > 4.0f && IsKeyDown(KEY_S));
    bool sharpTurn = (absSpd > 8.5f && (IsKeyDown(KEY_A) || IsKeyDown(KEY_D)));

    float rad = heading_deg * DEG2RAD;
    float fwdX = sin(rad), fwdZ = cos(rad);
    float rightX = cos(rad), rightZ = -sin(rad);

    float baseX = rick_x + fwdX * wheel_rear_offset;
    float baseZ = rick_z + fwdZ * wheel_rear_offset;

    float lx = baseX - rightX * wheel_track_half;
    float lz = baseZ - rightZ * wheel_track_half;
    float rx = baseX + rightX * wheel_track_half;
    float rz = baseZ + rightZ * wheel_track_half;

    if ((brakingHard || sharpTurn) && has_prev_skid)
    {
        float strength = brakingHard ? 0.55f : 0.35f;
        addSkidLine(prev_lx, prev_lz, lx, lz, strength);
        addSkidLine(prev_rx, prev_rz, rx, rz, strength);
    }

    prev_lx = lx;
    prev_lz = lz;
    prev_rx = rx;
    prev_rz = rz;
    has_prev_skid = true;
}

//Updates everything happening during gameplay
void updateGame(float dt)
{
    //Decreases remaining game time

    time_left -= dt;            //with passage of time , time left decreases

    //Reduces collision timers
    //  
    if (hit_cooldown > 0.0f)
    {
        hit_cooldown -= dt;        //time after anither hit 
    }

    if (hit_flash > 0.0f)
    {
        hit_flash -= dt;            //visual after a collision
    }

    //Moves the rickshaw

    moveRickshaw(dt, level_max_speed * setting_max_speed, rick_x, rick_z, heading_deg, speed);

    //Saves speed before collision slows it down

    float impact = fabs(speed);

    //Checks and handles wall collisions.
    bool touched = resolveWalls(walls, wall_count, rick_x, rick_z, speed);

    //Checks if the collision should count as a hit.
    if (touched && hit_cooldown <= 0.0f && impact > HIT_MIN_SPEED)
    {
        hits++;
        cash -= HIT_FINE;
        playCrashSound();

        //prevents money from becoming negative.
        if (cash < 0)
        {
            cash = 0;
        }

        //Starts collision timers.
        hit_cooldown = HIT_COOLDOWN;
        hit_flash = 0.4f;
    }

    //Checks passenger pickup and delivery.
    updatePassenger(dt, rick_x, rick_z);

    //Updates skid marks
    updateSkidMarks(dt);
}


//Called when the game ends.
void finishRun(int& state, bool won)
{
    run_won = won;
    if (won)
    {
        playLevelCompleteSound();
    }

    //Updates total player statistics.
    stats[STAT_GAMES]++;
    stats[STAT_CASH] += cash;

    if (run_best_trip > stats[STAT_BEST_TRIP])
    {
        stats[STAT_BEST_TRIP] = run_best_trip;
    }

    stats[STAT_DELIVERIES] += run_deliveries;
    stats[STAT_TRIP_TIME] += (int)run_trip_time;

    //Saves updated statistics.
    saveStats(stats);

    //clears the player name.
    player_name = "";

    //Shows the name screen if the score qualifies.
    if (qualifiesForHighScore(high_scores, cash))
    {
        state = STATE_NAME;
    }
    else
    {
        state = STATE_OVER;
    }
}


//======-----CAMERA

//stops the camera from going behind or inside house wals
void keepCameraOutOfWalls(Camera3D& cam)
{
    float dx = cam.position.x - rick_x;
    float dz = cam.position.z - rick_z;
    float bestHit = 1.0f;

    //1.chcks if line from rickshaw to camera crosses any house wall
    for (int i = 0; i < wall_count; i++)
    {
        float wx = walls[i][BX] - walls[i][AX];
        float wz = walls[i][BZ] - walls[i][AZ];
        float denom = dx * wz - dz * wx;

        if (fabs(denom) < 0.0001f)
        {
            continue;
        }

        float u = ((walls[i][AX] - rick_x) * wz - (walls[i][AZ] - rick_z) * wx) / denom;
        float v = ((walls[i][AX] - rick_x) * dz - (walls[i][AZ] - rick_z) * dx) / denom;

        if (u > 0.0f && u < bestHit && v >= 0.0f && v <= 1.0f)
        {
            bestHit = u;
        }
    }

    //if wall is btween rickshaw and camera pull camera forward infront of wall
    if (bestHit < 1.0f)
    {
        float safe = bestHit - 0.12f;
        if (safe < 0.22f)
        {
            safe = 0.22f;
        }
        cam.position.x = rick_x + dx * safe;
        cam.position.z = rick_z + dz * safe;
        cam.position.y = (road_y + 2.5f) + 3.5f * safe;
    }

    //2.pushes camera slightly away from wall surfaces so it doesnt clip corners
    for (int i = 0; i < wall_count; i++)
    {
        float abx = walls[i][BX] - walls[i][AX];
        float abz = walls[i][BZ] - walls[i][AZ];
        float length = abx * abx + abz * abz;
        if (length < 0.0001f)
        {
            continue;
        }

        float t = ((cam.position.x - walls[i][AX]) * abx + (cam.position.z - walls[i][AZ]) * abz) / length;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float closestX = walls[i][AX] + abx * t;
        float closestZ = walls[i][AZ] + abz * t;

        float cx = cam.position.x - closestX;
        float cz = cam.position.z - closestZ;
        float distance = sqrt(cx * cx + cz * cz);
        float minCamDist = 1.1f + walls[i][THICK] * 0.5f;

        if (distance < minCamDist)
        {
            if (distance < 0.0001f)
            {
                cx = 1.0f;
                cz = 0.0f;
                distance = 1.0f;
            }
            float push = minCamDist - distance;
            cam.position.x += (cx / distance) * push;
            cam.position.z += (cz / distance) * push;
        }
    }
}

//Immediately places the camera behind the rickshaw
void snapCamera(Camera3D& cam)
{
    //Gets the direction the rickshaw is facing
    float a = heading_deg * DEG2RAD;

    //Places the camera behind and above the rickshaw
    //x = r sin a
    cam.position = {
        rick_x - sin(a) * 10.0f,
        road_y + 6.0f,
        rick_z - cos(a) * 10.0f
    };

    keepCameraOutOfWalls(cam);

    //Makes the camera look towards the rickshaw
    cam.target = {
        rick_x,
        road_y + 1.0f,
        rick_z
    };
}

//Smoothly follows the rickshaw while driving
void followCamera(Camera3D& cam, float dt)
{
    //Gets the direction the rickshaw is facing
    float a = heading_deg * DEG2RAD;

    //Calculates where the camera should be
    Vector3 desired =
    {
        rick_x - sin(a) * 10.0f,
        road_y + 6.0f,
        rick_z - cos(a) * 10.0f
    };

    //Calculates how smoothly the camera should move
    float k = CAMERA_SMOOTH * dt;    //

    //Prevents the camera from moving too much
    if (k > 1.0f)
    {
        k = 1.0f;
    }

    //Smoothly moves the camera towards the rickshaw
    //Pnew = Pcurrent + (Ptarget - Pcurrent)*k
    cam.position.x += (desired.x - cam.position.x) * k;
    cam.position.y += (desired.y - cam.position.y) * k;
    cam.position.z += (desired.z - cam.position.z) * k;

    keepCameraOutOfWalls(cam);
    //very important addition

    //Keeps the camera looking at the rickshaw.
    cam.target = {
        rick_x,
        road_y + 1.0f,
        rick_z
    };
}



//======DRAWING

    //prints text on the sreen 
    //.c_str() used as raylib expects c style string
void drawString(const string& text, int posX, int posY, int fontSize, Color color)
{
    DrawText(text.c_str(), posX, posY, fontSize, color);
}

//prints text at center 

void drawCentered(const string& text, int posY, int fontSize, Color color)
{
    int w = MeasureText(text.c_str(), fontSize);
    DrawText(text.c_str(), (GetScreenWidth() - w) / 2, posY, fontSize, color);
}

//Checks whether the mouse clicked inside a button area for menue
bool buttonClicked(Rectangle button)
{
    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, button) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        playButtonClick();
        return true;
    }
    return false;
}

//draws one menu button with hover highlight and centrd text
void drawMenuButton(Rectangle button, const string& label, int fontSize, Color normalBg, Color hoverBg)
{
    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, button);

    Color bg = normalBg;
    Color border = WHITE;
    Color textColor = WHITE;

    if (hovered)
    {
        bg = hoverBg;
        border = GOLD;
        textColor = YELLOW;
    }

    DrawRectangleRounded(button, 0.25f, 8, bg);
    DrawRectangleRoundedLinesEx(button, 0.25f, 8, 2.5f, border);

    int textWidth = MeasureText(label.c_str(), fontSize);
    int textX = (int)(button.x + (button.width - textWidth) / 2.0f);
    int textY = (int)(button.y + (button.height - fontSize) / 2.0f);
    DrawText(label.c_str(), textX, textY, fontSize, textColor);
}

//draws all 4 main menue buttons
void drawMenuButtons()
{
    drawMenuButton(playButton, "START", 32, Fade(DARKGREEN, 0.85f), Fade(GREEN, 0.9f));
    drawMenuButton(statsButton, "STATS", 26, Fade(BLACK, 0.75f), Fade(DARKBLUE, 0.9f));
    drawMenuButton(settingsButton, "SETTINGS", 26, Fade(BLACK, 0.75f), Fade(DARKBLUE, 0.9f));
    drawMenuButton(quitButton, "QUIT", 26, Fade(MAROON, 0.8f), Fade(RED, 0.9f));
}

void drawMainMenu(bool modelsLoadedOK)
{
    ClearBackground(BLACK);
    //Draws the menu image across the entire window
    DrawTexturePro(
        menuBackground,
        //Original image dimensions
        { 0, 0,(float)menuBackground.width,(float)menuBackground.height },
        // Destination screen dimensions
        { 0, 0,(float)GetScreenWidth(), (float)GetScreenHeight() },
        { 0, 0 },
        0.0f,
        WHITE
    );

    drawMenuButtons();

    //Displays an error if the game assets are unavailable.
    if (!modelsLoadedOK)
    {
        DrawRectangle(10, 10, 480, 35, Fade(BLACK, 0.7f));
        DrawText("Game models could not load!", 20, 17, 20, RED);
    }
}
//draws all meshes belonging to the currently selected passenger group at (px, road_y, pz)
void drawPassenger(float px, float pz)
{
    if (passenger_model.meshCount > 0 && passenger_group_count > 0)
    {
        int group = passenger_mesh % passenger_group_count;
        int count = passenger_model.meshCount;
        if (count > 64) count = 64;
        Matrix transform = MatrixTranslate(px, road_y, pz);
        for (int m = 0; m < count; m++)
        {
            //only draw meshes that belong to this chosen character
            if (passenger_group_id[m] == group)
            {
                DrawMesh(passenger_model.meshes[m], passenger_model.materials[passenger_model.meshMaterial[m]], transform);
            }
        }
    }
}

//drwaing settings screen
//basic draw logic
void drawSettingsScreen()
{
    ClearBackground(BLACK);

    drawCentered("SETTINGS", 28, 48, WHITE);
    drawCentered("Use UP/DOWN to select and LEFT/RIGHT to adjust", 82, 18, LIGHTGRAY);

    int cardX = 180;
    int cardY = 115;
    int cardW = 640;
    int cardH = 270;
    DrawRectangleRounded({ (float)cardX, (float)cardY, (float)cardW, (float)cardH }, 0.08f, 8, Fade(DARKGRAY, 0.25f));
    DrawRectangleRoundedLinesEx({ (float)cardX, (float)cardY, (float)cardW, (float)cardH }, 0.08f, 8, 2.0f, Fade(WHITE, 0.45f));

    string maxLine = "Maximum speed: " + to_string((int)(setting_max_speed * 100.0f)) + "%";
    string accelLine = "Acceleration: " + to_string((int)(setting_acceleration * 100.0f)) + "%";
    string brakeLine = "Braking power: " + to_string((int)(setting_braking * 100.0f)) + "%";
    string steerLine = "Steering sensitivity: " + to_string((int)(setting_steering * 100.0f)) + "%";
    string volLine = "Sound volume: " + to_string((int)(setting_volume * 100.0f)) + "%";
    string fsLine = string("Fullscreen: ") + (IsWindowFullscreen() ? "ON" : "OFF");

    Color c0 = WHITE, c1 = WHITE, c2 = WHITE, c3 = WHITE, c4 = WHITE, c5 = WHITE;
    if (settings_selection == 0) { maxLine = ">  " + maxLine + "  <"; c0 = GOLD; }
    else if (settings_selection == 1) { accelLine = ">  " + accelLine + "  <"; c1 = GOLD; }
    else if (settings_selection == 2) { brakeLine = ">  " + brakeLine + "  <"; c2 = GOLD; }
    else if (settings_selection == 3) { steerLine = ">  " + steerLine + "  <"; c3 = GOLD; }
    else if (settings_selection == 4) { volLine = ">  " + volLine + "  <"; c4 = GOLD; }
    else if (settings_selection == 5) { fsLine = ">  " + fsLine + "  <"; c5 = GOLD; }

    int rowY[6] = { 132, 174, 216, 258, 300, 350 };
    DrawRectangleRounded({ (float)(cardX + 24), (float)(rowY[settings_selection] - 6), (float)(cardW - 48), 36.0f }, 0.2f, 6, Fade(WHITE, 0.12f));

    drawCentered(maxLine, rowY[0], 24, c0);
    drawCentered(accelLine, rowY[1], 24, c1);
    drawCentered(brakeLine, rowY[2], 24, c2);
    drawCentered(steerLine, rowY[3], 24, c3);
    drawCentered(volLine, rowY[4], 24, c4);
    drawCentered(fsLine, rowY[5], 24, c5);

    int barWidth = 280;
    int barHeight = 14;
    int barX = (GetScreenWidth() - barWidth) / 2;
    int barY = 328;
    float volRatio = setting_volume;
    if (volRatio < 0.0f) volRatio = 0.0f;
    if (volRatio > 1.0f) volRatio = 1.0f;

    DrawRectangle(barX, barY, barWidth, barHeight, Fade(WHITE, 0.15f));
    DrawRectangle(barX, barY, (int)(barWidth * volRatio), barHeight, (settings_selection == 4) ? GOLD : WHITE);
    DrawRectangleLines(barX, barY, barWidth, barHeight, WHITE);

    int ctrlY = 392;
    int ctrlH = 122;
    DrawRectangleRounded({ (float)cardX, (float)ctrlY, (float)cardW, (float)ctrlH }, 0.1f, 8, Fade(DARKGRAY, 0.2f));
    DrawRectangleRoundedLinesEx({ (float)cardX, (float)ctrlY, (float)cardW, (float)ctrlH }, 0.1f, 8, 1.5f, Fade(WHITE, 0.3f));

    drawCentered("CONTROLS", 402, 22, WHITE);
    drawCentered("W = Accelerate    |    S = Brake / Reverse", 434, 19, LIGHTGRAY);
    drawCentered("A = Left   |   D = Right   |   P = Pause   |   R = Reset", 464, 19, LIGHTGRAY);

    drawCentered("Press ESC or ENTER to return", 542, 22, WHITE);
    //making it look nice
}

void drawWastedScreen()
{
    ClearBackground(BLACK);

    //Dark red overlay
    DrawRectangle(
        0, 0,
        GetScreenWidth(),
        GetScreenHeight(),
        Fade(MAROON, 0.45f)
    );

    //Main GTA-inspired text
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

void drawSkidMarks()
{
    for (int i = 0; i < skid_count; i++)
    {
        if (skid_alpha[i] <= 0.01f) continue;

        Vector3 startPos = { skid_x1[i], road_y + 0.08f, skid_z1[i] };
        Vector3 endPos = { skid_x2[i], road_y + 0.08f, skid_z2[i] };
        DrawLine3D(startPos, endPos, Fade(BLACK, skid_alpha[i]));
        //drawing them
        //they fade after some time(alpha)
    }
}

void drawWorld(const Camera3D& cam)
{
    //update camera positon for distnce fog shader
    //send current camera position every frame so fog distance updates as the camera moves
    if (fog_shader.id > 0 && fog_cam_loc >= 0)
    {
        float camPos[3] = { cam.position.x, cam.position.y, cam.position.z };
        SetShaderValue(fog_shader, fog_cam_loc, camPos, SHADER_UNIFORM_VEC3);
    }
    if (fog_shader.id > 0 && fog_cam_loc >= 0)
    {
        float camPos[3] = { cam.position.x, cam.position.y, cam.position.z };
        SetShaderValue(fog_shader, fog_cam_loc, camPos, SHADER_UNIFORM_VEC3);
    }

    //draw both sides of road and tree faces so they dont look invisible
    rlDisableBackfaceCulling();
    DrawModel(map_model, { 0.0f, 0.0f, 0.0f }, 1.0f, WHITE);
    rlEnableBackfaceCulling();

    drawSkidMarks();

    //white dashed centre line (positions come from centerline_dashes.txt, exported from the Blender road centre line)
    for (int i = 0; i < dash_count; i++)
    {
        rlPushMatrix();
        rlTranslatef(dashes[i][0], dash_y, dashes[i][1]);
        rlRotatef(dashes[i][2], 0.0f, 1.0f, 0.0f);
        DrawCube({ 0.0f, 0.0f, 0.0f }, 0.25f, 0.05f, dashes[i][3], WHITE);
        rlPopMatrix();
    }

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

    float markerX = pickup_spots[target][GX];
    float markerZ = pickup_spots[target][GZ];

    //spawn pasenger directly inside the green pickup spot on the road
    if (!has_passenger)
    {
        drawPassenger(markerX, markerZ);
    }
    Color beaconColor;

    if (has_passenger)
    {
        //60 per light water colour thats red 
        beaconColor = Fade(RED, 0.55f);
    }
    else
    {
        beaconColor = Fade(GREEN, 0.35f);
    }
    //at respect target 8 feet upward then road 
    rlDisableDepthMask();
    DrawCube({ markerX, road_y + 8.0f, markerZ }, 1.8f, 16.0f, 1.8f, beaconColor);
    rlEnableDepthMask();
}

//Converts a world position to a minimap pixel position centered on the rickshaw
Vector2 toMiniMap(float wx, float wz, int x0, int y0)
{
    Vector2 p;
    float half = MINIMAP_SIZE * 0.5f;
    p.x = x0 + half + (wx - rick_x) * MINIMAP_ZOOM;
    p.y = y0 + half + (wz - rick_z) * MINIMAP_ZOOM;
    return p;
}

void drawMiniMap()
{
    int x0 = GetScreenWidth() - MINIMAP_SIZE - 15;
    int y0 = GetScreenHeight() - MINIMAP_SIZE - 15;

    DrawRectangle(x0, y0, MINIMAP_SIZE, MINIMAP_SIZE, Fade(BLACK, 0.55f));

    //clip walls and gates strictly inside the minimap square
    BeginScissorMode(x0, y0, MINIMAP_SIZE, MINIMAP_SIZE);

    for (int i = 0; i < wall_count; i++)                      //walls
    {
        Vector2 a = toMiniMap(walls[i][AX], walls[i][AZ], x0, y0);
        Vector2 b = toMiniMap(walls[i][BX], walls[i][BZ], x0, y0);
        DrawLineV(a, b, Fade(LIGHTGRAY, 0.6f));
    }

    int target = has_passenger ? drop_gate : pickup_gate;

    for (int i = 0; i < gate_count; i++)                      //inactive gates
    {
        if (i == target) continue;
        Vector2 g = toMiniMap(pickup_spots[i][GX], pickup_spots[i][GZ], x0, y0);
        DrawCircleV(g, 3.5f, GRAY);
    }

    EndScissorMode();

    //draw active target marker, clamped to the minimap border if zoomed past it
    Vector2 tg = toMiniMap(pickup_spots[target][GX], pickup_spots[target][GZ], x0, y0);
    if (tg.x < x0 + 6) tg.x = (float)(x0 + 6);
    if (tg.x > x0 + MINIMAP_SIZE - 6) tg.x = (float)(x0 + MINIMAP_SIZE - 6);
    if (tg.y < y0 + 6) tg.y = (float)(y0 + 6);
    if (tg.y > y0 + MINIMAP_SIZE - 6) tg.y = (float)(y0 + MINIMAP_SIZE - 6);

    float pulse = 5.0f + 2.0f * sinf((float)GetTime() * 6.0f);
    Color gateColor = has_passenger ? RED : GREEN;
    DrawCircleV(tg, pulse, gateColor);

    //rickshaw at the center + heading line
    Vector2 r = { x0 + MINIMAP_SIZE * 0.5f, y0 + MINIMAP_SIZE * 0.5f };
    float a = heading_deg * DEG2RAD;
    Vector2 head = { r.x + sin(a) * 11.0f, r.y + cos(a) * 11.0f };
    DrawLineEx(r, head, 2.5f, YELLOW);
    DrawCircleV(r, 4.5f, YELLOW);

    DrawRectangleLines(x0, y0, MINIMAP_SIZE, MINIMAP_SIZE, WHITE);
}

//Arrow at the top of the screen that points toward the current target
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
    float dx = pickup_spots[target][GX] - rick_x;
    float dz = pickup_spots[target][GZ] - rick_z;

    float rel = atan2(dx, dz) - heading_deg * DEG2RAD;       //angle relative to where we face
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

    //direction on screen: up = straight ahead, left = target is on our left
    //represents direction of the vector
    float ux = -sin(rel);
    float uy = -cos(rel);

    Vector2 tail = { cx - ux * 22.0f, cy - uy * 22.0f };
    Vector2 tip = { cx + ux * 35.0f, cy + uy * 35.0f };

    //two short lines going backwards from the tip, rotated +-30 degrees, make the arrow head
    float bx = -ux, by = -uy;
    float cs = cos(0.52f), sn = sin(0.52f);
    Vector2 head1 = { tip.x + (bx * cs - by * sn) * 14.0f, tip.y + (bx * sn + by * cs) * 14.0f };
    Vector2 head2 = { tip.x + (bx * cs + by * sn) * 14.0f, tip.y + (-bx * sn + by * cs) * 14.0f };

    DrawCircle((int)cx, (int)cy, 48.0f, Fade(BLACK, 0.35f));
    DrawLineEx(tail, tip, 6.0f, c);
    DrawLineEx(tip, head1, 6.0f, c);
    DrawLineEx(tip, head2, 6.0f, c);

    int meters = (int)sqrt(dx * dx + dz * dz);
    drawCentered(to_string(meters) + " m", 152, 18, DARKBLUE);
}

//hud that appears on top left of screen and bottom left
void drawHUD()
{
    drawString("Level " + to_string(level) + "/" + to_string(MAX_LEVELS), 10, 10, 20, DARKBLUE);
    drawString("Cash: Rs. " + to_string(cash), 10, 35, 20, DARKGREEN);
    drawString("Deliveries: " + to_string(deliveries) + "/" + to_string(level_target), 10, 60, 20, DARKBLUE);
    Color timeColor;
    if (time_left < 10.0f)
    {
        timeColor = RED;
    }
    else
    {
        timeColor = DARKBLUE;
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
        drawString("Drop at: " + gate_name[target] + " (RED marker)", 10, 140, 20, DARKBLUE);

        float mood = getPassengerMood(mission_time);
        int fare = getFare(pickup_gate, drop_gate, mission_time);
        drawString("Fare now: Rs. " + to_string(fare), 10, 165, 20, DARKGREEN);

        //passenger patience
        float t = (mood - MIN_MOOD) / (1.0f - MIN_MOOD);    //1 = happy, 0 = fed up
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
        DrawRectangleLines(10, 192, 200, 14, DARKBLUE);
        drawString("Passenger patience", 10, 210, 16, DARKBLUE);
    }
    else
    {
        drawString("Pick up at: " + gate_name[target] + " (GREEN marker)", 10, 140, 20, DARKGREEN);
    }

    drawString("W/S drive + reverse, A/D steer, P pause", 10, GetScreenHeight() - 28, 18, DARKBLUE);
    drawString("Fares: Rs. " + to_string(REWARD_SHORT) + " / " + to_string(REWARD_MEDIUM) + " / " + to_string(REWARD_LONG)
        + " (drops to " + to_string((int)(MIN_MOOD * 100)) + "% if you are slow)", 10, GetScreenHeight() - 52, 16, DARKGREEN);
    drawString("Press P for Pause Menu.", 10, GetScreenHeight() - 72, 16, DARKBLUE);

    drawMiniMap();
    drawDirectionArrow();

    if (hit_flash > 0.0f)
    {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, 0.2f));
        drawCentered("CRASH!  -Rs. " + to_string(HIT_FINE), 260, 40, RED);
    }
}

void drawPauseMenu()
{
    //pause menu
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));
    drawCentered("PAUSED", 175, 58, WHITE);
    drawMenuButton(continueButton, "CONTINUE", 28, Fade(DARKGREEN, 0.85f), Fade(GREEN, 0.9f));
    drawMenuButton(pauseMainMenuButton, "MAIN MENU", 26, Fade(MAROON, 0.8f), Fade(RED, 0.9f));
}

void drawHighScores(int startY)
{
    drawCentered("HIGH SCORES", startY, 24, GOLD);
    for (int i = 0; i < MAX_SCORES; i++)
    {
        string row = to_string(i + 1) + ".  " + high_names[i] + "   Rs. " + to_string(high_scores[i]);
        drawCentered(row, startY + 32 + i * 26, 22, WHITE);
    }
}

//stats screen
//again basic draw logic
void drawStatsScreen()
{
    ClearBackground(BLACK);

    drawCentered("LIFETIME STATS", 20, 48, WHITE);
    DrawLine(280, 76, 720, 76, Fade(WHITE, 0.4f));

    int cardX = 200;
    int cardY = 90;
    int cardW = 600;
    int cardH = 240;
    DrawRectangleRounded({ (float)cardX, (float)cardY, (float)cardW, (float)cardH }, 0.08f, 8, Fade(DARKGRAY, 0.25f));
    DrawRectangleRoundedLinesEx({ (float)cardX, (float)cardY, (float)cardW, (float)cardH }, 0.08f, 8, 2.0f, Fade(WHITE, 0.45f));

    int avg = 0;
    if (stats[STAT_DELIVERIES] > 0)
    {
        avg = stats[STAT_TRIP_TIME] / stats[STAT_DELIVERIES];
    }

    int labelX = cardX + 45;
    int valueX = cardX + cardW - 45;

    string vGames = to_string(stats[STAT_GAMES]);
    string vCash = "Rs. " + to_string(stats[STAT_CASH]);
    string vDeliv = to_string(stats[STAT_DELIVERIES]);
    string vBest = "Rs. " + to_string(stats[STAT_BEST_TRIP]);
    string vAvg = to_string(avg) + " s";

    int y = 108;
    int gap = 44;

    drawString("Games played", labelX, y, 24, LIGHTGRAY);
    drawString(vGames, valueX - MeasureText(vGames.c_str(), 24), y, 24, WHITE);
    DrawLine(labelX, y + 34, valueX, y + 34, Fade(WHITE, 0.15f));

    y += gap;
    drawString("Total cash earned", labelX, y, 24, LIGHTGRAY);
    drawString(vCash, valueX - MeasureText(vCash.c_str(), 24), y, 24, GOLD);
    DrawLine(labelX, y + 34, valueX, y + 34, Fade(WHITE, 0.15f));

    y += gap;
    drawString("Total deliveries", labelX, y, 24, LIGHTGRAY);
    drawString(vDeliv, valueX - MeasureText(vDeliv.c_str(), 24), y, 24, WHITE);
    DrawLine(labelX, y + 34, valueX, y + 34, Fade(WHITE, 0.15f));

    y += gap;
    drawString("Best single trip", labelX, y, 24, LIGHTGRAY);
    drawString(vBest, valueX - MeasureText(vBest.c_str(), 24), y, 24, WHITE);
    DrawLine(labelX, y + 34, valueX, y + 34, Fade(WHITE, 0.15f));

    y += gap;
    drawString("Average delivery time", labelX, y, 24, LIGHTGRAY);
    drawString(vAvg, valueX - MeasureText(vAvg.c_str(), 24), y, 24, WHITE);

    drawHighScores(350);

    drawCentered("Press ENTER to go back", 555, 22, WHITE);
    //made it look nice by using curved rectangles
}


//====MAIN

int main()
{
    //start window and audio so things dont crash maybe
    InitWindow(1000, 600, "Rickshaw Rush: Lahore");
    SetExitKey(KEY_NULL);
    //pressing esc does not exit now
    RenderTexture2D target = LoadRenderTexture(1000, 600);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    InitAudioDevice();
    rlSetClipPlanes(0.5, 1000.0);
    SetTargetFPS(60);
    SetRandomSeed((unsigned int)time(nullptr));
    //Loads the main menu background image.
    menuBackground = LoadTexture((DATA_DIR + "images/main_menu.png").c_str());
    loadUISounds();

    bool mapDataLoaded = loadMapData();
    bool wallsLoaded = loadWalls();
    loadDashes();
    bool modelsLoadedOK = loadModels();
    if (mapDataLoaded)
    {
        buildGateDistances();
        computePickupSpots();
        computeMapBounds();
        pushWallsBack(wall_pushback);
    }
    loadHighScores(high_scores, high_names);
    loadStats(stats);

    Camera3D camera = { 0 };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    snapCamera(camera);

    int state = menu;

    //main loop where everything runs until user closes it
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        float winW = (float)(GetScreenWidth)();
        float winH = (float)(GetScreenHeight)();
        float winScale = winW / 1000.0f;
        if (winH / 600.0f < winScale) winScale = winH / 600.0f;
        float winX = (winW - 1000.0f * winScale) * 0.5f;
        float winY = (winH - 600.0f * winScale) * 0.5f;
        SetMouseOffset((int)(-winX), (int)(-winY));
        SetMouseScale(1.0f / winScale, 1.0f / winScale);

        //------ update ----------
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
            //Select a setting to adjust.
            if (IsKeyPressed(KEY_UP))
            {
                settings_selection--;
                if (settings_selection < 0) settings_selection = 5;
            }
            else if (IsKeyPressed(KEY_DOWN))
            {
                settings_selection++;
                if (settings_selection > 5) settings_selection = 0;
            }

            //Adjust the selected setting.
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
                else if (settings_selection == 4)
                {
                    setting_volume += change;
                    if (setting_volume < 0.0f) setting_volume = 0.0f;
                    if (setting_volume > 1.0f) setting_volume = 1.0f;
                    SetMasterVolume(setting_volume);
                    playButtonClick();
                }
                else if (settings_selection == 5)
                {
                    ToggleFullscreen();
                    playButtonClick();
                }
            }

            //Restore default driving and audio settings.
            if (IsKeyPressed(KEY_R))
            {
                setting_max_speed = 1.0f;
                setting_acceleration = 1.0f;
                setting_braking = 1.0f;
                setting_steering = 1.0f;
                setting_volume = 1.0f;
                SetMasterVolume(setting_volume);
                playButtonClick();
            }

            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER))
            {
                playButtonClick();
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
        //button inputs/updating state of game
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
                        playLevelCompleteSound();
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
            if (buttonClicked(continueButton) || IsKeyPressed(KEY_P))
            {
                state = play;
            }
            else if (buttonClicked(pauseMainMenuButton) || IsKeyPressed(KEY_M))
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

        //keep engine sound matching if we playing or not
        updateEngineSound(state == play);

        //------ draw ----------
        BeginDrawing();
        BeginTextureMode(target);
        ClearBackground(sky_fog_color);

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
            drawWorld(camera);
            EndMode3D();
            drawHUD();

            if (state == pause)
            {
                drawPauseMenu();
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
                //winning screen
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

        //let user type there name if they got high scroe
        EndTextureMode();
        ClearBackground(BLACK);
        DrawTexturePro(target.texture, { 0.0f, 0.0f, 1000.0f, -600.0f }, { winX, winY, 1000.0f * winScale, 600.0f * winScale }, { 0.0f, 0.0f }, 0.0f, WHITE);
        EndDrawing();
    }

    //clean up stuff before program exit
    unloadModels();
    unloadUISounds();
    if (menuBackground.id > 0)
    {
        UnloadTexture(menuBackground);
    }
    UnloadRenderTexture(target);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
