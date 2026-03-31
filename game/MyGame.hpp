#pragma once

const int WIDTH=1280;
const int HEIGHT=960;

class MyGame:public Game{
    vector<Character*> characters;

    Character *background;
    Character *interior;

    float roadOffset;
    float roadSpeed;

    void setup() {
        roadOffset=0.0f;
        roadSpeed=420.0f;

        background=new Character(renderer,1,"background",".bmp",0,0);
        background->idle();
        characters.push_back(background);

        interior=new Character(renderer,1,"interior",".bmp",0,0);
        interior->idle();
        characters.push_back(interior);
    }

    void update(float dt){
        background->update(dt);
        interior->update(dt);

        roadOffset+=roadSpeed*dt;
        if (roadOffset>=80.0f) roadOffset-=80.0f;
    }

    void keyHandler(SDL_Keycode symbol){
        if (symbol==SDLK_UP) roadSpeed+=40.0f;
        if (symbol==SDLK_DOWN && roadSpeed>80.0f) roadSpeed-=40.0f;
    }

    void drawRoad(){
        int horizon=HEIGHT/2+90;
        int bottom=HEIGHT;
        int segments=36;
        int segmentHeight=(bottom-horizon)/segments;

        for (int i=0;i<segments;i++){
            int y1=horizon+i*segmentHeight;
            int y2=y1+segmentHeight+1;

            float t1=(float)(y1-horizon)/(bottom-horizon);
            float t2=(float)(y2-horizon)/(bottom-horizon);

            int halfRoad1=(int)(35+t1*420);
            int halfRoad2=(int)(35+t2*420);

            int center=WIDTH/2;

            int left1=center-halfRoad1;
            int right1=center+halfRoad1;
            int left2=center-halfRoad2;
            int right2=center+halfRoad2;

            SDL_SetRenderDrawColor(renderer, 55, 10, 90, 255);
            SDL_RenderDrawLine(renderer,left1,y1,left2,y2);
            SDL_RenderDrawLine(renderer,right1,y1,right2,y2);

            SDL_Rect band;
            band.x=left1;
            band.y=y1;
            band.w=right1-left1;
            band.h=y2-y1;

            if (i%2==0) SDL_SetRenderDrawColor(renderer, 45, 8, 75, 255);
            else SDL_SetRenderDrawColor(renderer, 60, 12, 95, 255);
            SDL_RenderFillRect(renderer,&band);

            SDL_SetRenderDrawColor(renderer, 255, 90, 220, 255);
            SDL_RenderDrawLine(renderer,left1,y1,left2,y2);
            SDL_RenderDrawLine(renderer,right1,y1,right2,y2);

            int dashIndex=(int)((i+(roadOffset/10.0f)))%4;
            if (dashIndex<2){
                int midW1=(int)(3+t1*18);
                int midW2=(int)(3+t2*18);
                int mid1=center-midW1/2;
                int mid2=center-midW2/2;

                SDL_SetRenderDrawColor(renderer, 255, 210, 40, 255);
                SDL_RenderDrawLine(renderer,mid1,y1,mid2,y2);
                SDL_RenderDrawLine(renderer,mid1+midW1,y1,mid2+midW2,y2);
            }
        }
    }

    void draw(){
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

        background->draw(renderer);
        drawRoad();
        interior->draw(renderer);
    }

  public:
    MyGame():Game(WIDTH,HEIGHT,"Music Guesser Prototype"){}

    ~MyGame(){
        for (auto c:characters) delete c;
    }
};