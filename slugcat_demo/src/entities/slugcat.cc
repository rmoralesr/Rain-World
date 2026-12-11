#include "slugcat.hh"

void Initialize(Slugcat_t *slugcat){
    slugcat->body.radius = 7.5;
    slugcat->hips.radius = 7.5;
}

void Update(Slugcat_t *slugcat){
    slugcat->anchor = ToFloat( GetMousePosition() );

    Vector2f_t delta = Sub( slugcat->anchor, slugcat->body.position );
    slugcat->body.velocity = Mult( Normalized(delta), Min(32.0f, Length(delta)));
    Update(&slugcat->body);

    Vector2f_t hips_target = Sum(slugcat->body.position, {0,10});
    SpringPull(&slugcat->hips, hips_target, 0.1, 10);
    Update(&slugcat->hips);

    slugcat->tail[0].position = Sum(slugcat->hips.position,{0,2});
    slugcat->tail[0].velocity = slugcat->hips.velocity;
    Vector2f_t tail_target;
    for (int i = 1; i < 4; i++){

        Vector2f_t dir;
        if (Length(slugcat->tail[i-1].velocity) < 1) {
            Vector2f_t norm = Normalized(Sum(slugcat->tail[i].velocity,{0,-1}));
            if (norm.y < -0.95) dir = {0,-1};
            else dir = norm;
        } else {
            dir = Normalized(slugcat->tail[i-1].velocity);
        }

        tail_target = Sum(slugcat->tail[i-1].position, Mult(dir, -5));

        SpringPull(&slugcat->tail[i], tail_target, 0.1, 10);
        Update(&slugcat->tail[i]);
    }

    
}
void Draw(Slugcat_t *slugcat){

    Vector2_t displace = {0,0};
    if (g_input.F5){
        displace = {20,0};
    }

    Rect_t body_rect = {{0,0}, g_assets.Body.size};
    SetCenter(&body_rect, ToInt(slugcat->body.position) );
    Draw(g_assets.Body, Sum(body_rect.position,Mult(displace,3)));

    Rect_t head_rect = {Sub(body_rect.position, {0,5}), g_assets.Head.size};
    Draw(g_assets.Head, Sum(head_rect.position,Mult(displace,1)));

    Rect_t hips_rect = {{0,0}, g_assets.Hips.size};
    SetCenter(&hips_rect, ToInt(slugcat->hips.position) );
    Draw(g_assets.Hips, Sum(hips_rect.position,Mult(displace,4)));

    unsigned char fill_color;
    if (g_input.F4) fill_color = 255;
    else fill_color = 1;

    unsigned char line_color;
    if (g_input.F3) line_color = 5;
    else line_color = 1;

    DrawTangents(Center(body_rect), slugcat->body.radius, Center(hips_rect), slugcat->hips.radius, line_color, fill_color);

    for (int i = 0; i < 3; i++){
        DrawTangents(ToInt(slugcat->tail[3-i].position), 2.5*i, ToInt(slugcat->tail[3-i-1].position), 2.5*(i+1), line_color, fill_color);
    }

    if (g_input.F1){
        for (int i = 0; i < 4; i++){
            DrawCircle(ToInt(slugcat->tail[i].position), 2, 3);
        }
    }

    if (g_input.F2){
        DrawCircle(ToInt(slugcat->body.position), 2, 4);
        DrawCircle(ToInt(slugcat->hips.position), 2, 4);

        DrawCircle(Sum(Center(body_rect),Mult(displace,1)), 2, 4);
        DrawCircle(Sum(Center(body_rect),Mult(displace,2)), 2, 4);
        DrawCircle(Sum(Center(body_rect),Mult(displace,3)), 2, 4);
        DrawCircle(Sum(Center(hips_rect),Mult(displace,4)), 2, 4);
    }

    Rect_t face_rect = {{0,0}, g_assets.Face.size};
    SetCenter(&face_rect, Center(head_rect));
    Draw(g_assets.Face, Sum(face_rect.position,Mult(displace,2)));

    //TintColor(255, 0);
}

