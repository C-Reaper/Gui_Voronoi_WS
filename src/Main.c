#if defined __linux__
#include "/home/codeleaded/System/Static/Library/WindowEngine.h"
#include "/home/codeleaded/System/Static/Library/Worley.h"
#elif defined _WINE
#include "/home/codeleaded/System/Static/Library/WindowEngine.h"
#include "/home/codeleaded/System/Static/Library/Worley.h"
#elif defined _WIN32
#include "F:/home/codeleaded/System/Static/Library/WindowEngine.h"
#include "F:/home/codeleaded/System/Static/Library/Worley.h"
#elif defined(__APPLE__)
#error "Apple not supported!"
#else
#error "Platform not supported!"
#endif

Worley wy;
Vec2* selected;
Sprite sprite;

void Setup(AlxWindow* w){
	Random_Set(Time_Nano());
	
	sprite = Sprite_Load("./assets/TuxDrunk.png");
	
	wy = Worley_New(200.0f,200.0f,0);
	selected = NULL;

	Worley_SetBoxBoundaryEdges(&wy,1);

	for(int i = 0;i<5000;i++){
		const float x = Random_f64_MinMax(0.0f,1.0f);
		const float y = Random_f64_MinMax(0.0f,1.0f);
		const unsigned int pixel = Sprite_Sample(&sprite,x,y);
		const float light = Pixel_Lightness_N(pixel);

		if(light < 0.25f){
			Vector_Push(&wy.points,(Vec2[]){{
				.x = wy.box.p.x + x * wy.box.d.x,
				.y = wy.box.p.y + y * wy.box.d.y
			}});
		}
	}
}
void Update(AlxWindow* w){
	wy.tv.ZoomSpeed = 1.0f * w->ElapsedTime;
	TransformedView_HandlePanZoom(&wy.tv,w->Strokes,GetMouse());
	const Vec2 m = TransformedView_ScreenWorldPos(&wy.tv,GetMouse());

	if(Stroke(ALX_MOUSE_L).PRESSED){
		selected = Worley_Find(&wy,m,WORLEY_RADIUS);
		if(!selected){
			Vector_Push(&wy.points,(Vec2[]){ m });
		}
	}else if(Stroke(ALX_MOUSE_L).DOWN){
		if(selected) *selected = m;
	}else if(Stroke(ALX_MOUSE_L).RELEASED){
		selected = NULL;
	}else if(Stroke(ALX_MOUSE_R).DOWN){
		const int ind = Worley_FindI(&wy,m,WORLEY_RADIUS);
		if(ind >= 0){
			Vector_Remove(&wy.points,ind);
		}
	}

	Worley_CalcCentroids(&wy);
	Worley_MoveToCentroids(&wy,w->ElapsedTime);

	for(int i = 0;i<wy.points.size;i++){
        Vec2* const p = (Vec2*)Vector_Get(&wy.points,i);
		
		if(p->x < wy.box.p.x){
			p->x = wy.box.p.x;
		}else if(p->x > wy.box.p.x + wy.box.d.x){
			p->x = wy.box.p.x + wy.box.d.x;
		}
		if(p->y < wy.box.p.y){
			p->y = wy.box.p.y;
		}else if(p->y > wy.box.p.y + wy.box.d.y){
			p->y = wy.box.p.y + wy.box.d.y;
		}
	}

	Worley_Update(&wy);

	Clear(WHITE);

	const Vec2 sd = TransformedView_WorldScreenLength(&wy.tv,(Vec2){ WORLEY_RADIUS,WORLEY_RADIUS });
	const Rect sarea = TransformedView_WorldScreenRect(&wy.tv,wy.box);
	Rect_RenderWire(WINDOW_STD_ARGS,sarea,BLACK,1.0f);

	Worley_RenderPoints(&wy,WINDOW_STD_ARGS,BLACK);
	//Worley_Render(&wy,WINDOW_STD_ARGS);
}
void Delete(AlxWindow* w){
	Worley_Free(&wy);
	Sprite_Free(&sprite);
}

int main(){
    if(Create("Voronoi Weighted Stippling",1900,1000,1,1,Setup,Update,Delete))
        Start();
    return 0;
}