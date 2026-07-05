#ifndef UNTITLED_MINMAP_H
#define UNTITLED_MINMAP_H
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>
typedef struct{
SDL_Rect pos1,pos2;
SDL_Surface *img;
}IMAGE;


typedef struct{
SDL_Rect postxt;
TTF_Font *font;
SDL_Surface *windtxt;
SDL_Color col;

}TEXT;

typedef struct{
  IMAGE map1,perso;
  TEXT t1;
  int w,h;
  SDL_Rect engPos;
  Uint32 engCol;
  int count;
  int stop;
}MINMAP;

typedef struct{
  IMAGE perso;
  int direction;
}PERSO;



typedef struct{
  IMAGE  x,o,bk;
  int tabSuiv[10];
  int joueur ;
  int nbtour;
  TEXT txt;
  int w,h;
}TicTakTo;




void initMap(MINMAP *m);
void afficheMinMap(MINMAP m,SDL_Surface* screen);
void afficheTemps(int temps,MINMAP m,SDL_Surface* screen);
void MAJMinimap(SDL_Rect posJ, MINMAP * m, int redimensionnement);
void animerMinimap(MINMAP *m,SDL_Surface* screen);
SDL_Color GetPixel(SDL_Surface *pSurface, int x, int y);
int collisionPP(PERSO p, SDL_Surface *Masque,int r,int g,int b);



void initialiserTic (TicTakTo * t);
void afficherTic(TicTakTo t,SDL_Surface* ecran);
int atilgagne(int tabSuivi[]);
void Resultat (TicTakTo t,SDL_Surface* ecran);
void liberer( TicTakTo t);
int minmax(int tabSuivi[], int joueur);
void calcul_coup(int tabSuivi[]);

#endif