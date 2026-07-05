#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>
#include <SDL/SDL_mixer.h>
#include "minmap.h"


int main(int argc , char *argv[]){
    SDL_Init(SDL_INIT_EVERYTHING);
    TTF_Init();
    SDL_Surface* window;
    window=SDL_SetVideoMode(1200,720,32,SDL_HWSURFACE | SDL_DOUBLEBUF);

    int run=1;
    SDL_Event event;

    IMAGE bk,bkMask;
    bk.img=IMG_Load("map.png");
    bkMask.img=IMG_Load("mask.png");
    PERSO p;
    p.perso.img=IMG_Load("perso.png");
    p.perso.pos1.x=300;
    p.perso.pos1.y=200;

    Uint32 color=SDL_MapRGB(window->format,0,0,0);

    int tmp=0;
    MINMAP m;
    m.w=1200;
    m.h=720;
    initMap(&m);

    SDL_Rect rect1;
    rect1.x=m.w-m.map1.img->w-20;
    rect1.y=0;
    rect1.w=m.map1.img->w+20;
    rect1.h=m.map1.img->h+20;


    TicTakTo tik;
    tik.h=720;
    tik.w=1200;
    initialiserTic(&tik);
    int x,y,coup;

    while(run){
        SDL_PollEvent(&event);

        tmp=SDL_GetTicks();
        SDL_BlitSurface(bk.img,NULL,window,NULL);
        SDL_BlitSurface(p.perso.img,NULL,window,&p.perso.pos1);
        SDL_FillRect(window,&rect1,color);
        MAJMinimap(p.perso.pos1,&m,21);
        afficheMinMap(m,window);
        afficheTemps(tmp,m,window);
        if(collisionPP(p,bkMask.img,0,0,0)==1){
            m.stop=1;
        }
        else if(collisionPP(p,bkMask.img,255,0,0)==1){
            m.stop=1;
            animerMinimap(&m,window);
        }
        else{
            m.stop=0;
        }

        switch (event.type)
        {
        case SDL_KEYDOWN:
            if(event.key.keysym.sym==SDLK_RIGHT){
                p.direction=2;
                if(m.stop==0)
                    p.perso.pos1.x+=4;
                if(p.perso.pos1.x>=m.w-p.perso.img->w)
                    p.perso.pos1.x=m.w-p.perso.img->w;
            }
            if(event.key.keysym.sym==SDLK_LEFT){
                p.direction=4;
                if(m.stop==0)
                    p.perso.pos1.x-=4;
                if(p.perso.pos1.x<=0)
                    p.perso.pos1.x=0;
            }
            if(event.key.keysym.sym==SDLK_UP){
                p.direction=1;
                if(m.stop==0)
                    p.perso.pos1.y-=4;
                if(p.perso.pos1.y<=0)
                    p.perso.pos1.y=0;
            }
            if(event.key.keysym.sym==SDLK_DOWN){
                p.direction=3;
                if(m.stop==0)
                    p.perso.pos1.y+=4;
                if(p.perso.pos1.y>=m.h-p.perso.img->h)
                    p.perso.pos1.y=m.h-p.perso.img->h;
            }
            break;
        }




            // xo


            // afficherTic(tik,window);
            // if(tik.nbtour<9){
            //     if((tik.nbtour+tik.joueur)%2==0&&atilgagne(tik.tabSuiv)!=-1){
            //         calcul_coup(tik.tabSuiv);
            //         tik.nbtour++;
            //     }
            //     else{
            //         if(event.type==SDL_MOUSEBUTTONDOWN){
            //             x=(event.button.x-tik.bk.pos1.x)/(tik.bk.img->w/3);
            //             y=(event.button.y-tik.bk.pos1.y)/(tik.bk.img->h/3);
            //             coup=3*y+x;
            //             if(tik.tabSuiv[coup]==0){
            //                 tik.tabSuiv[coup]=-1;
            //                 tik.nbtour++;
            //             }
            //         }
            //     }
            // }
            // if(atilgagne(tik.tabSuiv)!=0) {
            //     afficherTic(tik,window);
            //     Resultat(tik,window);
            // }

        if(event.type==SDL_QUIT)
            run=0;
        SDL_Flip(window);
    }
    return 0;
}
