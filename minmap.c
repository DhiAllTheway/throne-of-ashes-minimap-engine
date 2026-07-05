#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>
#include <SDL/SDL_mixer.h>
#include "minmap.h"

void initMap(MINMAP *m){
    m->map1.img=IMG_Load("minmap.png");
    m->map1.pos1.x=m->w-m->map1.img->w-10;
    m->map1.pos1.y=10;

    m->t1.postxt.x=0;
    m->t1.postxt.y=10;
    m->t1.font=TTF_OpenFont("Minecraft.ttf",50);
    m->t1.col.r=255;
    m->t1.col.g=255;
    m->t1.col.b=255;

    m->perso.img=IMG_Load("persoMinmap.png");

    m->count=0;
    m->engPos.x=m->map1.pos1.x+m->map1.img->w/2-10;
    m->engPos.y=m->map1.pos1.y+m->map1.img->h-20;
    m->engPos.w=20;
    m->engPos.h=20;

    m->stop=0;
}

void afficheMinMap(MINMAP m,SDL_Surface* screen){
    SDL_BlitSurface(m.map1.img,NULL,screen,&m.map1.pos1);
    SDL_BlitSurface(m.perso.img,NULL,screen,&m.perso.pos1);
}

void afficheTemps(int temps,MINMAP m,SDL_Surface* screen){
    int seconds=0,minuts=0;
    char time[30];
    seconds=temps/1000;
    minuts=seconds/60;
    seconds=seconds-minuts*60;
    sprintf(time,"%02d:%02d",minuts,seconds);
    m.t1.windtxt=TTF_RenderText_Blended(m.t1.font,time,m.t1.col);
    SDL_BlitSurface(m.t1.windtxt,NULL,screen,&m.t1.postxt);
}


void MAJMinimap(SDL_Rect posJoueur, MINMAP * m, int redimensionnement){
    m->perso.pos1.x=m->map1.pos1.x+posJoueur.x * redimensionnement/100;
    m->perso.pos1.y=m->map1.pos1.y+posJoueur.y * (redimensionnement-5)/100;
}

void animerMinimap(MINMAP *m,SDL_Surface* screen){
    m->count++;
    if(m->count>0&&m->count<50){
        m->engCol=SDL_MapRGB(screen->format,0,255,0);
    }
    else if(m->count>=50&&m->count<100){
        m->engCol=SDL_MapRGB(screen->format,0,0,255);
    }
    if(m->count>=100)
        m->count=0;
    SDL_FillRect(screen,&m->engPos,m->engCol);
}


SDL_Color GetPixel(SDL_Surface *pSurface, int x, int y)
{
    SDL_Color color;
    Uint32 col = 0;
    // Determine Pos
    char *pPosition = (char *)pSurface->pixels;
    pPosition += (pSurface->pitch * y);
    pPosition += (pSurface->format->BytesPerPixel * x);
    memcpy(&col, pPosition, pSurface->format->BytesPerPixel);
    // convertir color
    SDL_GetRGB(col, pSurface->format, &color.r, &color.g, &color.b);
    return (color);
}  


int collisionPP(PERSO p, SDL_Surface *Masque,int r,int g,int b){
    // 1 top
    // 2 right 
    // 3 buttom
    // 4 left;
    SDL_Color color;
     // 2 right
    if(p.direction==2){
        for(int i=p.perso.pos1.y;i<p.perso.pos1.y+p.perso.img->h;i++){
            color=GetPixel(Masque,p.perso.pos1.x+p.perso.img->w,i);
            if(color.r==r&&color.g==g&&color.b==b)
                return 1;
        }
    }
    // 4 left;
    else if(p.direction==4){
        for(int i=p.perso.pos1.y;i<p.perso.pos1.y+p.perso.img->h;i++){
            color=GetPixel(Masque,p.perso.pos1.x,i);
            if(color.r==r&&color.g==g&&color.b==b)
                return 1;
        }
    }
    // 1 top
    else if(p.direction==1){
        for(int i=p.perso.pos1.x;i<p.perso.pos1.x+p.perso.img->w;i++){
            color=GetPixel(Masque,i,p.perso.pos1.y);
            if(color.r==r&&color.g==g&&color.b==b)
                return 1;
        }
    }
    // 3 down
    else if(p.direction==3){
        for(int i=p.perso.pos1.x;i<p.perso.pos1.x+p.perso.img->w;i++){
            color=GetPixel(Masque,i,p.perso.pos1.y+p.perso.img->h);
            if(color.r==r&&color.g==g&&color.b==b)
                return 1;
        }
    }
    return 0;
}





/////////////: ticktacktooo


void initialiserTic (TicTakTo * t){
    t->bk.img=IMG_Load("tic/b.png");
    t->o.img=IMG_Load("tic/o.png");
    t->x.img=IMG_Load("tic/x.png");

    t->bk.pos1.x=t->w/2-t->bk.img->w/2;
    t->bk.pos1.y=t->h/2-t->bk.img->h/2;

    for (int i = 0; i < 9; i++)
        t->tabSuiv[i]=0;

    t->txt.font=TTF_OpenFont("28 Days Later.ttf",60);
    t->txt.postxt.x=t->w-300;
    t->txt.postxt.y=t->h-400;
    t->txt.col.r=255;
    t->txt.col.g=255;
    t->txt.col.b=255;

    t->nbtour=0;
    t->joueur=1;
}


void afficherTic(TicTakTo t,SDL_Surface* ecran){
    SDL_BlitSurface(t.bk.img,NULL,ecran,&t.bk.pos1);
    int j=0;
    for(int i=0;i<9;i++){
        if(i>2&&i<6)
            j=1;
        else if(i>5&&i<9)
            j=2;
        if(t.tabSuiv[i]==-1){
            t.x.pos1.x=t.bk.pos1.x+(t.bk.img->w*(i%3))/3; 
            t.x.pos1.y=t.bk.pos1.y+(t.bk.img->h*j)/3;
            SDL_BlitSurface(t.x.img,NULL,ecran,&t.x.pos1);
        }
        else if(t.tabSuiv[i]==1){
            t.o.pos1.x=t.bk.pos1.x+(t.bk.img->w*(i%3))/3;
            t.o.pos1.y=t.bk.pos1.y+(t.bk.img->h*j)/3;
            SDL_BlitSurface(t.o.img,NULL,ecran,&t.o.pos1);
        }
    }
}

int atilgagne(int tabSuivi[]){
    int lGagnantes[8][3] = {{0, 1, 2}
                            ,{0, 4, 8}, 
                            {3, 4, 5},
                            {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {2, 4, 6}};
    for(int i=0;i<8;i++){
        if(tabSuivi[lGagnantes[i][0]]==tabSuivi[lGagnantes[i][1]]&&tabSuivi[lGagnantes[i][1]]==tabSuivi[lGagnantes[i][2]])
            return tabSuivi[lGagnantes[i][0]];
    }
}


void Resultat(TicTakTo t,SDL_Surface* ecran){
    char message[100];
    if(atilgagne(t.tabSuiv)==1)
        strcpy(message,"computer won");
    else if(atilgagne(t.tabSuiv)==-1)
        strcpy(message,"player won");
    else 
        strcpy(message,"t3adol");


    t.txt.windtxt= TTF_RenderText_Blended(t.txt.font,message,t.txt.col);
    SDL_BlitSurface(t.txt.windtxt,NULL,ecran,&t.txt.postxt);
}


int minmax(int tabSuivi[],int joueur){
    int gagnant = atilgagne(tabSuivi);
    if (gagnant != 0)
        return gagnant * joueur;
    int coup = -1;
    int score = -2;
    int i;
    for (i = 0; i < 9; i++)
    {
        if (tabSuivi[i] == 0)
        {
        {
            tabSuivi[i] = joueur;
            int mmscore = -minmax(tabSuivi, joueur * -1);
            if (mmscore > score)
            {
            score == mmscore;
            coup = i;
            }
            tabSuivi[i] = 0;
        }
        }
    }
    if (coup == -1)
        return 0;
    return score;
}

void calcul_coup(int tabSuivi[]){
    int coup = -1;
    int score = -2;
    int i;
    for (i = 0; i < 9; i++)
    {
        if (tabSuivi[i] == 0)
        {
        tabSuivi[i] = 1;
        int mmscore = -minmax(tabSuivi, -1);
        tabSuivi[i] = 0;
        if (mmscore > score)
        {
            score = mmscore;
            coup = i;
        }
        }
    }
    tabSuivi[coup] = 1;
}