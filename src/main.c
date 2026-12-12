#include "eadk.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "geometry.h"

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "MATHS PRO";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;
#define W 320
#define H 240
#define BLACK 0x0000
#define WHITE 0xFFFF
#define BLUE 0x001F
#define CYAN 0x07FF
#define GREY 0x8410
#define YELLOW 0xFFE0
#define RED 0xF800
#define GREEN 0x07E0
static void fill(eadk_color_t c){eadk_rect_t r={0,0,W,H};eadk_display_push_rect_uniform(r,c);}
static void txt(int x,int y,const char*s,eadk_color_t fg,eadk_color_t bg){eadk_display_draw_string(s,(eadk_point_t){x,y},false,fg,bg);}
static void line(int y,eadk_color_t c){eadk_rect_t r={8,y,304,1};eadk_display_push_rect_uniform(r,c);}
static void header(const char*t){fill(BLACK);txt(8,5,"MATHS PRO",CYAN,BLACK);txt(190,5,"N0120",GREY,BLACK);line(20,BLUE);txt(8,27,t,WHITE,BLACK);}
static eadk_keyboard_state_t keys(void){return eadk_keyboard_scan();}
static bool pressed(eadk_keyboard_state_t k,eadk_key_t key){return eadk_keyboard_key_down(k,key);}
static void wait_release(void){while(keys()!=0)eadk_timing_msleep(20);}
static void wait_key(void){while(keys()==0)eadk_timing_msleep(20);wait_release();}
static void pause_msg(const char*s){txt(8,216,s,YELLOW,BLACK);wait_key();}
static void menu(const char*t,const char**items,int n,int*sel){uint64_t k=keys();if(pressed(k,eadk_key_up)){*sel=(*sel+n-1)%n;wait_release();}else if(pressed(k,eadk_key_down)){*sel=(*sel+1)%n;wait_release();}header(t);for(int i=0;i<n;i++){eadk_color_t bg=i==*sel?BLUE:BLACK;txt(12,48+i*25,i==*sel?">":" ",CYAN,bg);txt(28,48+i*25,items[i],i==*sel?WHITE:GREY,bg);}txt(8,216,"HAUT/BAS OK:ouvrir BACK:retour",YELLOW,BLACK);}
static bool back_pressed(void){return pressed(keys(),eadk_key_back);}
static bool read_number(const char*label,double*out){char buf[24]="";int n=0;while(1){header("SAISIE NUMERIQUE");txt(8,48,label,WHITE,BLACK);txt(8,80,buf,CYAN,BLACK);txt(8,130,"Chiffres, signe -, point",GREY,BLACK);txt(8,216,"OK:valider BACK:annuler",YELLOW,BLACK);uint64_t k=keys();if(pressed(k,eadk_key_back)){wait_release();return false;}if(pressed(k,eadk_key_ok)){wait_release();if(!n)return false;char*end=0;double v=strtod(buf,&end);if(end==buf||*end||!isfinite(v))return false;*out=v;return true;}eadk_key_t km[]={eadk_key_zero,eadk_key_one,eadk_key_two,eadk_key_three,eadk_key_four,eadk_key_five,eadk_key_six,eadk_key_seven,eadk_key_eight,eadk_key_nine,eadk_key_minus,eadk_key_dot};const char*cs="0123456789.-";for(int i=0;i<12;i++)if(pressed(k,km[i])){if(n<22&&(cs[i]!='.'||!strchr(buf,'.'))&&(cs[i]!='-'||n==0)){buf[n++]=cs[i];buf[n]=0;}wait_release();break;}eadk_timing_msleep(20);}}
static bool read_vec(const char*n,Vec3*v){char l[32];snprintf(l,sizeof(l),"%s.x",n);if(!read_number(l,&v->x))return false;snprintf(l,sizeof(l),"%s.y",n);if(!read_number(l,&v->y))return false;snprintf(l,sizeof(l),"%s.z",n);return read_number(l,&v->z);}
static void show_vec(const char*n,Vec3 v,int y){char b[64];snprintf(b,sizeof(b),"%s=(%.5g ; %.5g ; %.5g)",n,v.x,v.y,v.z);txt(8,y,b,WHITE,BLACK);}
static void coplanarity(void){Vec3 a,b,c,d;if(!read_vec("A",&a)||!read_vec("B",&b)||!read_vec("C",&c)||!read_vec("D",&d))return;Vec3 ab={b.x-a.x,b.y-a.y,b.z-a.z},ac={c.x-a.x,c.y-a.y,c.z-a.z},ad={d.x-a.x,d.y-a.y,d.z-a.z};double det=det3(ab,ac,ad);header("COPLANARITE");show_vec("AB",ab,52);show_vec("AC",ac,76);show_vec("AD",ad,100);char bdet[48];snprintf(bdet,sizeof(bdet),"Det = %.8g",det);txt(8,138,bdet,CYAN,BLACK);txt(8,166,fabs(det)<1e-9?"Points coplanaires":"Points non coplanaires",fabs(det)<1e-9?GREEN:RED,BLACK);txt(8,190,"det(AB,AC,AD)",GREY,BLACK);pause_msg("OK pour continuer");}
static void linear_combo(void){Vec3 u,v,w,t;double sol[3]={0};if(!read_vec("u",&u)||!read_vec("v",&v)||!read_vec("w",&w)||!read_vec("Cible",&t))return;int r=solve3(u,v,w,t,sol);header("COMBINAISON LINEAIRE");if(r==1){char b[60];snprintf(b,sizeof(b),"a = %.7g",sol[0]);txt(8,65,b,CYAN,BLACK);snprintf(b,sizeof(b),"b = %.7g",sol[1]);txt(8,90,b,CYAN,BLACK);snprintf(b,sizeof(b),"c = %.7g",sol[2]);txt(8,115,b,CYAN,BLACK);txt(8,155,"Solution unique",GREEN,BLACK);}else txt(8,90,r==0?"Aucune solution":"Infinite de solutions",r==0?RED:YELLOW,BLACK);txt(8,180,"Elimination de Gauss.",GREY,BLACK);pause_msg("OK pour continuer");}
static void parametric(void){Vec3 p,u;if(!read_vec("Point P",&p)||!read_vec("Direction u",&u))return;header("DROITE PARAMETRIQUE");char b[64];snprintf(b,sizeof(b),"x = %.5g + %.5g t",p.x,u.x);txt(8,60,b,WHITE,BLACK);snprintf(b,sizeof(b),"y = %.5g + %.5g t",p.y,u.y);txt(8,88,b,WHITE,BLACK);snprintf(b,sizeof(b),"z = %.5g + %.5g t",p.z,u.z);txt(8,116,b,WHITE,BLACK);txt(8,160,"t appartient a R",CYAN,BLACK);pause_msg("OK pour continuer");}
static void lines(void){Vec3 p,u,q,v,ip;double s=0,t=0;if(!read_vec("P1",&p)||!read_vec("u1",&u)||!read_vec("P2",&q)||!read_vec("u2",&v))return;int r=line_relation(p,u,q,v,&ip,&s,&t);header("POSITION DES DROITES");const char*lab[]={"Secantes","Paralleles distinctes","Confondues","Gauches"};txt(8,65,lab[r],CYAN,BLACK);if(r==0){show_vec("I",ip,100);char b[64];snprintf(b,sizeof(b),"s=%.5g t=%.5g",s,t);txt(8,130,b,WHITE,BLACK);}txt(8,180,"Test vectoriel et coplanarite.",GREY,BLACK);pause_msg("OK pour continuer");}
static void geometry(void){const char*it[]={"Coplanarite","Combinaison lineaire","Droite parametrique","Position de 2 droites","Retour"};int s=0;while(1){menu("GEOMETRIE",it,5,&s);uint64_t k=keys();if(pressed(k,eadk_key_ok)){wait_release();if(s==0)coplanarity();else if(s==1)linear_combo();else if(s==2)parametric();else if(s==3)lines();else return;}if(back_pressed()){wait_release();return;}eadk_timing_msleep(20);}}
static void help_page(int p){const char*pages[][4]={{"GEOMETRIE","det(a,b,c) = a . (b x c)","Coplanaires ssi determinant nul","Droite : P + t u"},{"LIMITES","exp(x) -> +inf si x -> +inf","exp(x) -> 0 si x -> -inf","x^n/exp(x) -> 0 (+inf)"},{"VARIATIONS","f' > 0 : f croissante","f' < 0 : f decroissante","f'=0 : point critique possible"},{"RAPPELS","(exp x)' = exp x","(x^n)' = n*x^(n-1)","1/x : domaine R\{0}"}};header(pages[p][0]);for(int i=1;i<4;i++)txt(8,58+(i-1)*32,pages[p][i],WHITE,BLACK);txt(8,216,"GAUCHE/DROITE:pages BACK:retour",YELLOW,BLACK);}
static void help(void){int p=0;while(1){help_page(p);uint64_t k=keys();if(pressed(k,eadk_key_right)){p=(p+1)%4;wait_release();}else if(pressed(k,eadk_key_left)){p=(p+3)%4;wait_release();}else if(pressed(k,eadk_key_back)){wait_release();return;}eadk_timing_msleep(20);}}
static void limits(void){const char*it[]={"Croissances comparees","Exponentielle","Comparaison / encadrement","Limites gauche/droite","Retour"};int s=0;while(1){menu("LIMITES",it,5,&s);uint64_t k=keys();if(pressed(k,eadk_key_ok)){wait_release();if(s==4)return;header("REGLES DE LIMITES");if(s==0){txt(8,60,"x^n / exp(x) -> 0 en +inf",WHITE,BLACK);txt(8,90,"exp(x) domine toute puissance",CYAN,BLACK);}else if(s==1){txt(8,60,"exp(x) -> +inf en +inf",WHITE,BLACK);txt(8,90,"exp(x) -> 0 en -inf",CYAN,BLACK);}else if(s==2){txt(8,60,"Encadrement : g <= f <= h",WHITE,BLACK);txt(8,90,"Si g et h -> L, alors f -> L",CYAN,BLACK);}else{txt(8,60,"Saisie symbolique non disponible",YELLOW,BLACK);txt(8,90,"Appliquer les regles et justifier",WHITE,BLACK);}txt(8,170,"Regles exactes, pas d'estimation.",GREY,BLACK);pause_msg("OK pour revenir");}if(back_pressed()){wait_release();return;}eadk_timing_msleep(20);}}
static void functions(void){const char*it[]={"Fonction rationnelle","Fonction exponentielle","Evaluation numerique","Retour"};int s=0;while(1){menu("ETUDE DE FONCTIONS",it,4,&s);uint64_t k=keys();if(pressed(k,eadk_key_ok)){wait_release();if(s==3)return;header("ETUDE DE FONCTIONS");if(s==0){txt(8,60,"Polynomes symboliques : a venir",YELLOW,BLACK);txt(8,90,"Domaine : denominateur non nul",WHITE,BLACK);}else if(s==1){txt(8,60,"(exp(u))' = u' * exp(u)",WHITE,BLACK);txt(8,90,"exp(x) est strictement positive",CYAN,BLACK);}else{txt(8,60,"Moteur symbolique non integre",YELLOW,BLACK);txt(8,90,"Evaluation a ajouter.",WHITE,BLACK);}pause_msg("OK pour revenir");}if(back_pressed()){wait_release();return;}eadk_timing_msleep(20);}}
static void variations(void){header("TABLEAU DE VARIATIONS");txt(8,52,"Mode manuel :",CYAN,BLACK);txt(8,82,"1) Trier les points critiques",WHITE,BLACK);txt(8,108,"2) Entrer le signe de f' par intervalle",WHITE,BLACK);txt(8,134,"3) Reporter images et limites",WHITE,BLACK);txt(8,170,"Calcul automatique symbolique",YELLOW,BLACK);txt(8,194,"non disponible dans cette version.",YELLOW,BLACK);pause_msg("OK pour revenir");}
static void settings(void){header("PARAMETRES");txt(8,58,"Precision : 5 decimales",WHITE,BLACK);txt(8,88,"Seuil numerique : 1e-9",WHITE,BLACK);txt(8,118,"Ecran : 320 x 240",WHITE,BLACK);pause_msg("OK pour revenir");}
int main(void){const char*items[]={"Geometrie dans l'espace","Limites","Etude de fonctions","Tableaux de variations","Aide et formules","Parametres"};int s=0;while(1){menu("MENU PRINCIPAL",items,6,&s);uint64_t k=keys();if(pressed(k,eadk_key_ok)){wait_release();if(s==0)geometry();else if(s==1)limits();else if(s==2)functions();else if(s==3)variations();else if(s==4)help();else settings();}eadk_timing_msleep(20);}return 0;}
