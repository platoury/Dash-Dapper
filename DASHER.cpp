#include <stdio.h> // 🌟internal library or standard one
#include "raylib.h" // 🌟external library
// 🌟Fixed size array
#define MAX_NEBULAS 10
// 🌟Default number of nebulas
int nebula_count = 0;
// ----------------------------------------------------------------------->           🌟FUCTIONS[PROTOTYPE]           <-----------------------------------------------------------------------
void animation_scarfy(float &running_time,const float update_time , int &frame,const int max_frame,Rectangle &rec);
void animation(float &running_time,const float update_time , int &frame,const int max_frame,Rectangle &rec);
void initializeNebulas(Texture2D nebula_texture, int window_width, int window_height);
// ----------------------------------------------------------------------->           🌟struct           <-----------------------------------------------------------------------
struct nebula_struct
{
    Texture2D nebula_texture; 
    Rectangle nebularec;
    Vector2 nebulapos;
    int frame_nebula;
    float running_time_nebula;
};
nebula_struct nebula_array[MAX_NEBULAS];
// ----------------------------------------------------------------------->           🌟MAIN FUCTION           <-----------------------------------------------------------------------
int main(void){
// 🌟window's dimensions by using arrays
int windows_dimension[2];
windows_dimension[0] = 1000; // width
windows_dimension [1] = 1000; // height
// sound device
InitAudioDevice();
// 🌟velocity of scarfy
int velocity{0}; // pulling upwards
// 🌟velocity of nebula
const int velocity_nebula{-750};
// 🌟jumpvelocity for scarfy
const int jump_velocity{-700};  
// 🌟gravity
const int gravity{1'700}; // 🌟pulling downwards
// 🌟is it at air
bool isitair{true}; // 🌟air
// 🌟image icon
Image icon = LoadImage("textures/icon.PNG");
// 🌟create window
InitWindow(windows_dimension[0],windows_dimension [1],"DASHER DAPPER");
// 🌟Images of scarfy
Texture2D scarfy = LoadTexture("textures/scarfy.png");
Rectangle scarfyrec;
scarfyrec.width = scarfy.width/6 ;
scarfyrec.height = scarfy.height;
scarfyrec.x = 0;
scarfyrec.y = 0;
Vector2 scarfypos; 
scarfypos.x = windows_dimension[0] / 2 - scarfyrec.width / 2;  // 🌟Center Scarfy horizontally
scarfypos.y = windows_dimension [1] / 2 - scarfyrec.height / 2;  // 🌟Center Scarfy vertically
// 🌟Images of the nebula   
Texture2D nebula_texture = LoadTexture("textures/12_nebula_spritesheet.png");
Rectangle nebularec;
nebularec.x = 0;
nebularec.y = 0;
nebularec.height=nebula_texture.height/8;
nebularec.width = nebula_texture.width/8;
//🌟set icon
SetWindowIcon(icon);
// 🌟set target FPS
// 🌟frame for scarfy
int frame_scarfy{0};
// 🌟animation inputs for nebula
const float update_time_nebula{1.0/12.0};
float running_time_nebula{0};
int frame_nebula{0};
// 🌟animation inputs for scarfy
const float update_time_scarfy{1.0/12.0};
float running_time_scarfy{0};
// 🌟Set the FPS
SetTargetFPS(60);
// 🌟game start{1}
// 🌟Game state
bool game_started_1 = false;
bool game_started_win = false;
bool game_won = false;
//----------------------------------------------------------------------->         // 🌟background texture photo [BACKGROUND]         <-----------------------------------------------------------------------
Texture2D background = LoadTexture("textures/far-buildings.png");
float background_scrolling_x{0};
// 🌟background texture photo [MID-BACKGROUND]
Texture2D mid_background = LoadTexture("textures/back-buildings.png");
float background_scrolling_x_mid{0};
// 🌟background texture photo [FORE-BACKGROUND]
Texture2D fore_background = LoadTexture("textures/foreground.png");
float background_scrolling_x_fore{0};
Texture2D finsih_flag = LoadTexture("textures/finish flag.PNG");
Rectangle finish_flag_rec;
finish_flag_rec.width = finsih_flag.width;
finish_flag_rec.height = finsih_flag.height;
finish_flag_rec.x = 0;
finish_flag_rec.y = 0;
//----------------------------------------------------------------------->         🌟 SOUND SYSTEM          <-----------------------------------------------------------------------
Sound jump_sound = LoadSound("sounds/Platoon jump.wav");
Sound main_menu_sound = LoadSound("sounds/main menu sound.wav");
Sound victory_sound = LoadSound("sounds/victory sound.wav");
Sound click_sound = LoadSound("sounds/button click.wav");
Sound lose_sound = LoadSound("sounds/lose sound.wav");
float finish_line;
// 🌟Logics for the sound for the game
bool jump_audio{false};
bool main_menu_audio{false};
bool victory_audio{false};
// 🌟lose logic
// 🌟score when the user pass the line
int score{0};
// 🌟 Logic for game lose
bool game_over = false;
while (!WindowShouldClose()) 
{
    // 🌟 delta time
    BeginDrawing();
    ClearBackground(BLACK);
    // 🌟 to make the game alot smoother
    float dT{GetFrameTime()};
    //🌟SOUND FOR THE GAME
    //----------------------------------------------------------------------->         🌟 Drawing background photos          <-----------------------------------------------------------------------
    // 🌟 for the background one
    background_scrolling_x -= 60 * dT; // 🌟 adjust the movement of the scroller screen
    if(background_scrolling_x <= -background.width*6){
        background_scrolling_x = 0;
    }
    Vector2 background_pos_1{background_scrolling_x,0};
    DrawTextureEx(background,background_pos_1,0,6.0,WHITE); // 🌟 the first background photo
    Vector2 background_pos_2{background_scrolling_x + background.width*6,0};
    DrawTextureEx(background,background_pos_2,0,6.0,WHITE); // 🌟 the second background photo
    // 🌟for the {MID} ground one
    background_scrolling_x_mid -= 60*dT;
    if(background_scrolling_x_mid <- mid_background.width*6){
        background_scrolling_x_mid = 0;
    }
    Vector2 mid_background_pos_1{background_scrolling_x_mid,0};
    DrawTextureEx(mid_background,mid_background_pos_1,0.0,6.0,WHITE); // 🌟 the first mid background photo
    Vector2 mid_background_pos_2{background_scrolling_x_mid + mid_background.width*6,0};
    DrawTextureEx(mid_background,mid_background_pos_2,0.0,6.0,WHITE); // 🌟 the first mid background photo
    // 🌟for the {FORE} ground one
    background_scrolling_x_fore -= 60*dT;
    if(background_scrolling_x_fore <- fore_background.width*6){
        background_scrolling_x_fore = 0;
    }
    Vector2 fore_background_pos_1{background_scrolling_x_fore,0};
    DrawTextureEx(fore_background,fore_background_pos_1,0.0,6.0,WHITE); // 🌟 the first fore background photo
    Vector2 fore_background_pos_2{background_scrolling_x_fore + fore_background.width*6,0};
    DrawTextureEx(fore_background,fore_background_pos_2,0.0,6.0,WHITE); // 🌟 the first fore background photo
    //----------------------------------------------------------------------->          🌟 Message promt          <-----------------------------------------------------------------------

     if (!(game_started_1) )
    {
        DrawText("Press M To Stop The Main Menu Sound",500,900,20,BLUE);
        DrawText("Press N To Play The Main Menu Sound Again",500,950,20,BLUE);
        if(!(main_menu_audio)){
            PlaySound(main_menu_sound);
            main_menu_audio = true;
        }
        if(IsKeyPressed(KEY_M)){
            StopSound(main_menu_sound);
            PlaySound(click_sound);
        }
        if(IsKeyPressed(KEY_N)){
            main_menu_audio = false;
            PlaySound(click_sound);
            }
        DrawText("Please make sure to Select the number of Nebulas (1-10) to run the game", 150, 400, 20, WHITE);
        DrawText("Press UP/DOWN to adjust, ENTER to start", 280, 450, 20, GRAY);
        if (IsKeyPressed(KEY_UP) && nebula_count < 10){
            nebula_count ++;
            initializeNebulas(nebula_texture, windows_dimension[0], windows_dimension[1]);
            PlaySound(click_sound);
        }
        if (IsKeyPressed(KEY_DOWN) && nebula_count > 0){
            nebula_count --;
            initializeNebulas(nebula_texture, windows_dimension[0], windows_dimension[1]);
            PlaySound(click_sound);
        }
        if(nebula_count == 0){
         
            DrawText("Please Select The Number Of Nebulas To Start The Game",70,550,30,BLUE);
        }
        if (IsKeyPressed(KEY_ENTER) && nebula_count != 0){
            PlaySound(click_sound);
             game_started_1 = true;
             game_won = false;
             game_started_win = true;
        }
        DrawText(TextFormat("Nebulas: %d", nebula_count), 450, 500, 25, YELLOW);
    } 
    else if (game_started_1 && game_started_win){
        //----------------------------------------------------------------------->           🌟Game's logic begins          <-----------------------------------------------------------------------
        // 🌟animation for nebula
        animation(running_time_nebula,update_time_nebula,frame_nebula,8,nebularec);
        if(scarfypos.y >= (windows_dimension [1] - scarfyrec.height)){
            // 🌟AT GROUND
            velocity = 0 ;
            isitair =false;
        }
        else
        {
            //🌟apply gravity --------> AT AIR
            velocity += gravity * dT;
            isitair = true;
        }
        if(IsKeyPressed(KEY_SPACE) && !isitair){
            // 🌟section of jumping
            velocity += jump_velocity; // 🌟pulling upwards
            jump_audio = true;
            if(jump_audio){
                PlaySound(jump_sound);
            }
        }
        if(IsKeyDown(KEY_D) && scarfypos.x <= windows_dimension[0]){
            scarfypos.x += 450 * dT;
            if(!isitair){
                animation_scarfy(running_time_scarfy,update_time_scarfy,frame_scarfy,6,scarfyrec);
            }
        }
        if(IsKeyDown(KEY_A) && scarfypos.x <= windows_dimension[0]){
            scarfypos.x -= 450 * dT;
            if(!isitair){
                animation_scarfy(running_time_scarfy,update_time_scarfy,frame_scarfy,6,scarfyrec);
            }
        }
        // 🌟update position
        scarfypos.y += velocity * dT;
        // 🌟draw texture of scarfy
        DrawTextureRec(scarfy,scarfyrec,scarfypos,WHITE);
        // 🌟Draw the nebula in the window's screen
        for (int i = 0; i < nebula_count; i++)
        {
            DrawTextureRec(nebula_array[i].nebula_texture,nebula_array[i].nebularec,nebula_array[i].nebulapos,WHITE);
            animation(nebula_array[i].running_time_nebula,update_time_nebula,nebula_array[i].frame_nebula,8,nebula_array[i].nebularec);
            nebula_array[i].nebulapos.x += velocity_nebula *dT;
            int padding_rectangle{20};
            Rectangle scarfyrec_for_collision_detection = {scarfypos.x + padding_rectangle, scarfypos.y + padding_rectangle, scarfyrec.width - padding_rectangle, scarfyrec.height - padding_rectangle};
            Rectangle nebulaRect_for_collision_detection = {nebula_array[i].nebulapos.x + padding_rectangle , nebula_array[i].nebulapos.y + padding_rectangle, 
            nebula_array[i].nebularec.width - padding_rectangle, nebula_array[i].nebularec.height - padding_rectangle};
            if(CheckCollisionRecs(scarfyrec_for_collision_detection,nebulaRect_for_collision_detection)){
                PlaySound(lose_sound);
                game_over = true;
                game_started_win = false;  
                break;
            }
        }
        if (nebula_count > 0) {
                Vector2 finsih_flag_pos;
                finsih_flag_pos.x = finish_line;
                finsih_flag_pos.y = windows_dimension[1] - finish_flag_rec.height;
                finish_line = nebula_array[nebula_count - 1].nebulapos.x + 400;
                if (finsih_flag_pos.x >= 0 && finsih_flag_pos.x <= windows_dimension[0]) {
                    DrawTextureRec(finsih_flag,finish_flag_rec,finsih_flag_pos,WHITE);
                }
            }
        if (scarfypos.x >=  finish_line){
            game_won = true;
            game_started_win = false;   
        }
    }
    //🌟promt message for score number
    DrawText(TextFormat("The Number Of Wins: %d",score),100,50,30,BLUE);
    //----------------------------------------------------------------------->          🌟 Restart Game Logic         <----------------------------------------------------------------------
    // 🌟Display congratulatory message and restart option
    if (game_won) {
        if(!(victory_audio)){
            PlaySound(victory_sound);
            victory_audio = true;
        }
        DrawText("CONGRATULATIONS, YOU WON!", 150, 300, 50, YELLOW);
        DrawText("Press ENTER to restart", 350, 400, 30, WHITE);
        if (IsKeyPressed(KEY_ENTER)) {
        // 🌟Reset game state
        PlaySound(click_sound);
        game_won = false;
        game_started_1 = false;
        nebula_count = 0;
        scarfypos = {(float)windows_dimension[0] / 2 - scarfyrec.width / 2, (float)windows_dimension[1] / 2 - scarfyrec.height / 2};
        initializeNebulas(nebula_texture, windows_dimension[0], windows_dimension[1]);
        score ++;
        victory_audio = false;
        }
    }
    if(game_over){
        DrawText("YOU LOSE", 150, 300, 50, YELLOW);
        DrawText("Press ENTER TO RESTART", 350, 400, 30, WHITE);
        if (IsKeyPressed(KEY_ENTER)) {
        // 🌟Reset game state
        PlaySound(click_sound);
        game_over = false;
        game_started_1 = false;
        nebula_count = 0;
        scarfypos = {(float)windows_dimension[0] / 2 - scarfyrec.width / 2, (float)windows_dimension[1] / 2 - scarfyrec.height / 2};
        initializeNebulas(nebula_texture, windows_dimension[0], windows_dimension[1]);

        }
    }
    EndDrawing();
}
CloseWindow();
UnloadTexture(finsih_flag);
UnloadSound(lose_sound);
UnloadSound(click_sound);
UnloadSound(victory_sound);
UnloadSound(main_menu_sound);
UnloadSound(jump_sound);
UnloadTexture(fore_background);
UnloadTexture(mid_background);
UnloadTexture(background);
UnloadTexture(nebula_texture);
UnloadImage(icon);
UnloadTexture(scarfy);
    return 0;
}
//----------------------------------------------------------------------->           🌟FUCTIONS           <-----------------------------------------------------------------------
// 🌟fuction for animation
void animation(float &running_time,const float update_time , int &frame,const int max_frame,Rectangle &rec){
float dT = GetFrameTime(); // 🌟the animation more smoother
running_time += dT;
if (running_time >= update_time)
{
    frame ++;
    rec.x = rec.width * frame;
    running_time = 0;
}
if(frame >= max_frame){
    frame = 0;
}
}
// 🌟fuction for initialize nebulas
// 🌟Drawing multiple nebulas
void initializeNebulas(Texture2D nebula_texture, int window_width, int window_height) {
    for (int i = 0; i < nebula_count; i++) {
        int random_number{GetRandomValue(2000,2500)};
        nebula_array[i].nebula_texture = nebula_texture;
        nebula_array[i].running_time_nebula = 0;
        nebula_array[i].frame_nebula = 0;
        nebula_array[i].nebularec = (Rectangle){0, 0, (float)(nebula_texture.width / 8), (float)(nebula_texture.height / 8)};
        nebula_array[i].nebulapos = (Vector2){(float)(window_width * i + random_number), window_height - nebula_array[i].nebularec.height};
    }
}
// 🌟animation for scarfy only
void animation_scarfy(float &running_time,const float update_time , int &frame,const int max_frame,Rectangle &rec){
float dT = GetFrameTime(); // 🌟the animation more smoother
running_time += dT;
if (running_time >= update_time)
{
    frame ++;
    rec.x = rec.width * frame;
    running_time = 0;
}
if(frame >= max_frame){
    frame = 0;
}
}
/* DDDDDDOOOOOOOONNNNNEEEE !!!!!!
Congratulation you finished the game produly
we have everything done <3<3<3 */