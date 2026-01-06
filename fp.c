#include <stdio.h>
#include <SDL2/SDL.h>
#include "tinyexpr.h"
#include <stdlib.h>

int w=900;
int h=600;

#define WHITE 0xFFFFFF

void draw_axes(SDL_Surface * surf,SDL_Rect rect,Uint32 color){
  int x_grid = w/2;
  int y_grid = h/2;

  // y axis
  rect.x = x_grid;
  rect.y = 0;
  rect.w = 1;
  rect.h = h;

  SDL_FillRect(surf,&rect,color);

  // x axis
  rect.x = 0;
  rect.y = y_grid;
  rect.w = w;
  rect.h = 1;

  SDL_FillRect(surf,&rect,color);

}

void plot(SDL_Surface * surf,SDL_Rect rect,const char* expr,double scale){
  printf("Evaluating : %s\n",expr);
  double x;
  te_variable vars[] = {{"x", &x,TE_VARIABLE, NULL}};

  int err;
  te_expr *n = te_compile(expr, vars, 1, &err);

  if(n){
    // using this :
    // screen_x = w/2 + x * scale;
    // screen_y = h/2 - y * scale;

    double y;

    for(int p_x = 0;p_x < w;++p_x){
      x = (p_x - (w/2)) / scale;
      y = te_eval(n);
      int p_y = h/2 - (int)(y*scale);
      if(p_y>=0 && p_y<h){
        rect.x = p_x;
        rect.y = p_y;
        SDL_FillRect(surf,&rect,WHITE);
      }
    }
    te_free(n);
  } else {
    printf("\t%*s^\nError near here\n", err-1, "");
    return;
  }

}

int main(int argc, char *argv[]){


  if(SDL_Init(SDL_INIT_VIDEO)!=0){
    printf("Error of SDL : %s\n",SDL_GetError());
    return 1; // bad exit
  }

  if(argc!=3){
    printf("Usage %s \"expression\" <scale>\n",argv[0]);
    return 1;
  }

  printf("The Plotter is Working !!\n");

  const char * expr = argv[1];
  double scale = strtod(argv[2], NULL);

  int x=0,y=0;

  SDL_Window * pwin = SDL_CreateWindow("Math Function Plotter",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,w,h,0);
  SDL_Surface * surf = SDL_GetWindowSurface(pwin);
  SDL_Rect rect = (SDL_Rect){x,y,1,1};
  Uint32 color = SDL_MapRGB(surf->format, 87, 87, 87);

  draw_axes(surf,rect,color);

  plot(surf,rect,expr,scale);

  SDL_UpdateWindowSurface(pwin);

  SDL_Event eve;
  int running =1;
  while(running){
    while(SDL_PollEvent(&eve)){
      if(eve.type == SDL_QUIT){
        running = 0;
      }
    }
    SDL_Delay(10);
  }

  printf("Signing off!!\n");
}