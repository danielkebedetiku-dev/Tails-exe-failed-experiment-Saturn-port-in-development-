#include <jo/jo.h>

// Fysikkonstanter (inspirerade av Mega Drive Sonic/Tails-fysik)
#define GRAVITY         0.21875f
#define JUMP_FORCE     -6.5f
#define ACCEL           0.046875f
#define DECEL           0.5f
#define FRICTION        0.046875f
#define TOP_SPEED       6.0f
#define GROUND_Y        160.0f

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
    bool grounded;
    bool facing_left;
    int state; // 0 = Normal, 1 = Jump, 2 = Spindash, 3 = Horror Event
} Player;

static Player player;
static float cam_x = 0.0f;
static bool horror_triggered = false;
static int glitch_timer = 0;

void init_player(void)
{
    player.x = 60.0f;
    player.y = GROUND_Y;
    player.vx = 0.0f;
    player.vy = 0.0f;
    player.grounded = true;
    player.facing_left = false;
    player.state = 0;
}

void update_physics(void)
{
    // Styrning (D-pad vänster/höger)
    if (jo_is_pad1_key_pressed(JO_KEY_LEFT))
    {
        if (player.vx > 0.0f)
            player.vx -= DECEL;
        else if (player.vx > -TOP_SPEED)
            player.vx -= ACCEL;
        player.facing_left = true;
    }
    else if (jo_is_pad1_key_pressed(JO_KEY_RIGHT))
    {
        if (player.vx < 0.0f)
            player.vx += DECEL;
        else if (player.vx < TOP_SPEED)
            player.vx += ACCEL;
        player.facing_left = false;
    }
    else
    {
        // Friktion när inga knappar trycks
        if (player.vx > 0.0f)
        {
            player.vx -= FRICTION;
            if (player.vx < 0.0f) player.vx = 0.0f;
        }
        else if (player.vx < 0.0f)
        {
            player.vx += FRICTION;
            if (player.vx > 0.0f) player.vx = 0.0f;
        }
    }

    // Hopp (A, B eller C på Saturn-kontrollen)
    if (player.grounded && (jo_is_pad1_key_down(JO_KEY_A) || jo_is_pad1_key_down(JO_KEY_B) || jo_is_pad1_key_down(JO_KEY_C)))
    {
        player.vy = JUMP_FORCE;
        player.grounded = false;
        player.state = 1;
    }

    // Gravitation
    if (!player.grounded)
    {
        player.vy += GRAVITY;
    }

    // Uppdatera position
    player.x += player.vx;
    player.y += player.vy;

    // Enkel markkollision (byts ut mot tilemap-kollision i nästa steg)
    if (player.y >= GROUND_Y)
    {
        player.y = GROUND_Y;
        player.vy = 0.0f;
        player.grounded = true;
        if (player.state == 1) player.state = 0;
    }

    // Kamera följer spelaren mjukt
    float target_cam = player.x - 140.0f;
    if (target_cam < 0.0f) target_cam = 0.0f;
    cam_x += (target_cam - cam_x) * 0.15f;

    // Horror-trigger vid X = 600 (t.ex. när Tails.exe dyker upp)
    if (player.x > 600.0f && !horror_triggered)
    {
        horror_triggered = true;
        glitch_timer = 120;
        jo_set_background_color(JO_COLOR_DarkRed);
    }

    if (glitch_timer > 0)
    {
        glitch_timer--;
        if (glitch_timer == 0)
            jo_set_background_color(JO_COLOR_Black);
    }
}

void draw_scene(void)
{
    int screen_x = (int)(player.x - cam_x);
    int screen_y = (int)player.y;

    // Rita markblock i relation till kameran
    for (int i = 0; i < 40; i++)
    {
        int tile_x = (i * 32) - ((int)cam_x % 32);
        jo_draw_background_line(tile_x, (int)GROUND_Y + 16, tile_x + 30, (int)GROUND_Y + 16, JO_COLOR_Green);
        jo_draw_background_line(tile_x, (int)GROUND_Y + 17, tile_x + 30, (int)GROUND_Y + 17, JO_COLOR_DarkGreen);
    }

    // Rita spelaren (platshållare tills vi laddar in Tails/Knuckles/Sonic .TGA)
    jo_draw_background_line(screen_x - 8, screen_y - 16, screen_x + 8, screen_y - 16, JO_COLOR_Yellow);
    jo_draw_background_line(screen_x - 8, screen_y + 16, screen_x + 8, screen_y + 16, JO_COLOR_Yellow);
    jo_draw_background_line(screen_x - 8, screen_y - 16, screen_x - 8, screen_y + 16, JO_COLOR_Yellow);
    jo_draw_background_line(screen_x + 8, screen_y - 16, screen_x + 8, screen_y + 16, JO_COLOR_Yellow);

    // HUD & Debug
    jo_printf(1, 1, "TAILS.EXE: FAILED EXPERIMENT - SATURN");
    jo_printf(1, 3, "X: %d  Y: %d", (int)player.x, (int)player.y);
    if (horror_triggered)
    {
        jo_printf(1, 5, "RUN... HE FOUND YOU.");
    }
}

void jo_main(void)
{
    jo_core_init(JO_COLOR_Black);
    init_player();
    jo_core_add_callback(update_physics);
    jo_core_add_callback(draw_scene);
    jo_core_run();
}
