#pragma once

class MediaManager{
    map<string,SDL_Texture *> images;
  public:
    SDL_Texture* read(SDL_Renderer *renderer,string fname,int &w,int &h){
        if (images.find(fname)==images.end()){
          string fullPath="./resources/images/"+fname;
          SDL_Surface* surface=SDL_LoadBMP(fullPath.c_str());
          if (surface==NULL) throw "Could not read bmp file";

          Uint32 key=SDL_MapRGB(surface->format,255,255,255);
          SDL_SetColorKey(surface,SDL_TRUE,key);

          SDL_Texture* texture=SDL_CreateTextureFromSurface(renderer,surface);
          SDL_FreeSurface(surface);
          if(texture==NULL) throw "Failed to create texture";
          images[fname]=texture;
        }
        SDL_Texture *result=images[fname];
        SDL_QueryTexture(result,NULL,NULL,&w,&h);
        return result;
    }
    ~MediaManager(){
        for (auto entry:images) SDL_DestroyTexture(entry.second);
    }
};

extern MediaManager mm;