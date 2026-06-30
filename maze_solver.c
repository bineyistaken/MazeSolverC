#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h> 
#include <time.h> 

/* Maksimum Sinirlar */
#define MAX_GENISLIK 120
#define MAX_YUKSEKLIK 60

/* Durumlar */
#define BOS 0
#define YOL 1
#define COZUM_YOLU 2

/* Modlar */
#define MOD_CIZIM 1
#define MOD_SILME 2
#define MOD_SERBEST 3
#define MOD_DUVAR 4
#define MOD_COZUM_BITTI 5 
#define MOD_TARAMA 6 

/* Renk Kodlari */
#define RENK_MAVI 9
#define RENK_YESIL 10
#define RENK_CYAN 11
#define RENK_KIRMIZI 12
#define RENK_BEYAZ 15
#define RENK_GRI 8
#define RENK_SARI 14

#define TRUE 1
#define FALSE 0

/* Global Degiskenler */
int harita[MAX_YUKSEKLIK][MAX_GENISLIK];
int cozumYolu[MAX_YUKSEKLIK][MAX_GENISLIK]; 

/* BFS Icin Queue Yapisi */
struct Nokta {
    int x;
    int y;
};

struct Nokta kuyruk[MAX_GENISLIK * MAX_YUKSEKLIK];
int parentX[MAX_YUKSEKLIK][MAX_GENISLIK];
int parentY[MAX_YUKSEKLIK][MAX_GENISLIK];
int ziyaret[MAX_YUKSEKLIK][MAX_GENISLIK];

/* Rastgele Labirent Icin Stack */
struct Nokta stack[MAX_GENISLIK * MAX_YUKSEKLIK];
int stackTop = 0;

/* --- YARDIMCI FONKSIYONLAR --- */

void renkDegis(int renkKodu) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), renkKodu);
}

void imleciBasaAl() {
    HANDLE hOut;
    COORD Position;
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    Position.X = 0;
    Position.Y = 0;
    SetConsoleCursorPosition(hOut, Position);
}

void imleciTasi(int x, int y) {
    HANDLE hOut;
    COORD Position;
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    Position.X = x;
    Position.Y = y;
    SetConsoleCursorPosition(hOut, Position);
}

void imleciGizle() {
    HANDLE consoleHandle;
    CONSOLE_CURSOR_INFO info;
    consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

int metinGiris(char *buffer, int maxLen) {
    int index = 0;
    char ch;
    
    buffer[0] = '\0';
    
    while (1) {
        ch = _getch();
        
        if (ch == 27) { /* ESC */
            return FALSE; 
        }
        else if (ch == 13) { /* ENTER */
            if (index > 0) { 
                buffer[index] = '\0';
                return TRUE;
            }
        }
        else if (ch == 8) { /* Backspace */
            if (index > 0) {
                index--;
                printf("\b \b"); 
            }
        }
        else if (index < maxLen - 1 && ch >= 32 && ch <= 126) { 
            buffer[index] = ch;
            index++;
            printf("%c", ch);
        }
    }
}

/* --- RASTGELE LABIRENT ALGORITMASI (DFS) --- */
void rastgeleLabirentOlustur(int genislik, int yukseklik) {
    int x, y;
    int komsular[4]; 
    int komsuSayisi;
    int secilen;
    int cx, cy, nx, ny;
    
    for(y=0; y<MAX_YUKSEKLIK; y++) {
        for(x=0; x<MAX_GENISLIK; x++) {
            harita[y][x] = BOS;
            cozumYolu[y][x] = 0; 
        }
    }

    stackTop = 0;
    stack[stackTop].x = 1;
    stack[stackTop].y = 1;
    stackTop++;
    
    harita[1][1] = YOL;

    while(stackTop > 0) {
        cx = stack[stackTop-1].x;
        cy = stack[stackTop-1].y;
        
        komsuSayisi = 0;
        
        if (cy - 2 > 0 && harita[cy-2][cx] == BOS) komsular[komsuSayisi++] = 0;
        if (cy + 2 < yukseklik - 1 && harita[cy+2][cx] == BOS) komsular[komsuSayisi++] = 1;
        if (cx - 2 > 0 && harita[cy][cx-2] == BOS) komsular[komsuSayisi++] = 2;
        if (cx + 2 < genislik - 1 && harita[cy][cx+2] == BOS) komsular[komsuSayisi++] = 3;
        
        if (komsuSayisi > 0) {
            secilen = komsular[rand() % komsuSayisi];
            
            if (secilen == 0) { nx = cx; ny = cy - 2; harita[cy-1][cx] = YOL; } 
            else if (secilen == 1) { nx = cx; ny = cy + 2; harita[cy+1][cx] = YOL; }
            else if (secilen == 2) { nx = cx - 2; ny = cy; harita[cy][cx-1] = YOL; }
            else if (secilen == 3) { nx = cx + 2; ny = cy; harita[cy][cx+1] = YOL; }
            
            harita[ny][nx] = YOL; 
            
            stack[stackTop].x = nx;
            stack[stackTop].y = ny;
            stackTop++;
        } else {
            stackTop--;
        }
    }

    harita[yukseklik-2][1] = YOL;
    harita[yukseklik-2][2] = YOL; 
    
    harita[1][genislik-2] = YOL;
    harita[1][genislik-3] = YOL; 
}


void ekraniCiz(int genislik, int yukseklik, int pX, int pY, int mevcutMod, int adimSayisi) {
    int x, y, i;
    
    imleciBasaAl(); 

    /* UST CERCEVE */
    renkDegis(RENK_BEYAZ);
    printf("%c", 218); 
    for(i=0; i < genislik-2; i++) printf("%c", 196); 
    printf("%c\n", 191); 

    /* ORTA ALAN */
    for (y = 0; y < yukseklik; y++) {
        if (y == yukseklik - 2) {
            renkDegis(RENK_YESIL); printf(">"); 
        } else {
            renkDegis(RENK_BEYAZ); printf("%c", 179); 
        }

        for (x = 0; x < genislik; x++) {
            
            if (x == pX && y == pY && mevcutMod != MOD_DUVAR && mevcutMod != MOD_COZUM_BITTI && mevcutMod != MOD_TARAMA) {
                if(mevcutMod == MOD_CIZIM) renkDegis(RENK_KIRMIZI);
                else if(mevcutMod == MOD_SILME) renkDegis(RENK_CYAN);
                else renkDegis(RENK_YESIL);
                printf("*"); 
            }
            else if (cozumYolu[y][x] == 1) {
                renkDegis(RENK_YESIL);
                printf("*");
            }
            else if (harita[y][x] == YOL) {
                if (mevcutMod == MOD_TARAMA || mevcutMod == MOD_COZUM_BITTI) {
                    printf(" "); 
                } else {
                    renkDegis(RENK_GRI);
                    printf(".");
                }
            } else {
                if (mevcutMod == MOD_DUVAR || mevcutMod == MOD_COZUM_BITTI || mevcutMod == MOD_TARAMA) {
                    renkDegis(RENK_BEYAZ);
                    printf("%c", 219); 
                } else {
                    printf(" "); 
                }
            }
        }

        if (y == 1) { 
            renkDegis(RENK_KIRMIZI); printf(">"); 
        } else {
            renkDegis(RENK_BEYAZ); printf("%c", 179); 
        }
        printf("\n");
    }

    renkDegis(RENK_BEYAZ);
    printf("%c", 192); 
    for(i=0; i < genislik-2; i++) printf("%c", 196);
    printf("%c\n", 217); 

    /* --- MENU --- */
    printf("\n");
    if(mevcutMod == MOD_CIZIM) renkDegis(RENK_KIRMIZI); else renkDegis(RENK_BEYAZ); printf("F1: Ciz"); renkDegis(RENK_GRI); printf(" | ");
    if(mevcutMod == MOD_SILME) renkDegis(RENK_KIRMIZI); else renkDegis(RENK_BEYAZ); printf("F2: Sil"); renkDegis(RENK_GRI); printf(" | ");
    if(mevcutMod == MOD_SERBEST) renkDegis(RENK_KIRMIZI); else renkDegis(RENK_BEYAZ); printf("F3: Gez"); renkDegis(RENK_GRI); printf(" | ");
    if(mevcutMod == MOD_DUVAR) renkDegis(RENK_KIRMIZI); else renkDegis(RENK_BEYAZ); printf("F4: Duvar"); renkDegis(RENK_GRI); printf(" | ");
    
    renkDegis(RENK_BEYAZ); printf("F5: Kaydet"); renkDegis(RENK_GRI); printf(" | ");
    renkDegis(RENK_BEYAZ); printf("F6: Yukle"); renkDegis(RENK_GRI); printf(" |\n");
    renkDegis(RENK_BEYAZ); printf("F7: Temizle"); renkDegis(RENK_GRI); printf(" | ");
    if(mevcutMod == MOD_TARAMA) renkDegis(RENK_KIRMIZI); else renkDegis(RENK_BEYAZ); printf("F8: En kisa yolu bul"); renkDegis(RENK_GRI); printf(" | ");
    renkDegis(RENK_BEYAZ); printf("F9: Rastgele"); renkDegis(RENK_GRI); printf(" | ");
    renkDegis(RENK_BEYAZ); printf("F10: Boyut"); renkDegis(RENK_GRI); printf(" |\n");
    renkDegis(RENK_BEYAZ); printf("ESC: Cikis");
    
    printf("\n\n");

    /* MOD ACIKLAMASI */
    printf(">> ");
    
    if (mevcutMod == MOD_TARAMA) {
        renkDegis(RENK_KIRMIZI); printf("Cozuluyor..... : ");
        renkDegis(RENK_BEYAZ);   printf("Bosluk ile durdur                                ");
    }
    else if (mevcutMod == MOD_COZUM_BITTI) {
        renkDegis(RENK_YESIL); printf("En kisa yol bulundu ! ");
        renkDegis(RENK_BEYAZ); printf("Uzunluk : %d adim                    ", adimSayisi);
    }
    else if (mevcutMod == MOD_CIZIM) {
        renkDegis(RENK_MAVI);  printf("CIZIM MODU     ");
        renkDegis(RENK_BEYAZ); printf(": Yon tuslariyla labirenti ciziniz.      ");
    } 
    else if (mevcutMod == MOD_SILME) {
        renkDegis(RENK_CYAN);  printf("SILME MODU     ");
        renkDegis(RENK_BEYAZ); printf(": 'Backspace' ile noktalari silin.       ");
    }
    else if (mevcutMod == MOD_SERBEST) {
        renkDegis(RENK_YESIL); printf("SERBEST DOLASMA");
        renkDegis(RENK_BEYAZ); printf(": Labirentte gezinin.                    ");
    }
    else if (mevcutMod == MOD_DUVAR) {
        renkDegis(RENK_BEYAZ); printf("LABIRENT HAZIR ");
        renkDegis(RENK_BEYAZ); printf(": Duvarlar olusturuldu.                  ");
    }
}

int main() {
    /* Degiskenler */
    int genislik = 0;
    int yukseklik = 0;
    int pX, pY;         
    int hedefX, hedefY; 
    int oyunDevam = TRUE;
    int programAcik = TRUE; 
    int yenidenBoyutlandir = FALSE; 
    int mevcutMod = MOD_CIZIM; 
    int i, x, y;
    int tus;
    int sonAdimSayisi = 0; 
    int silmeOnayi;
    int islemSonucu; 
    int kayitOnayi; 
    int kayitYapilsin; 
    
    /* BFS Degiskenleri */
    int bas, son;
    int komsular[4][2] = {{0,-1}, {0,1}, {-1,0}, {1,0}};
    int nx, ny, cx, cy;
    int yolBulundu;
    
    /* Yol Cizim Degiskenleri */
    struct Nokta yolListesi[MAX_GENISLIK * MAX_YUKSEKLIK];
    int yolUzunlugu;
    int tempX, tempY;
    
    /* Dosya */
    FILE *dosya;
    FILE *kontrolDosyasi;
    char dosyaAdi[50];

    srand(time(NULL));

    /* --- ANA PROGRAM DONGUSU --- */
    while (programAcik) {
        
        system("color 0F");
        system("cls");
        printf("--- LABIRENT EDITORU AI ---\n\n");
        
        genislik = 0;
        yukseklik = 0;

        while(genislik < 30 || genislik > 70) {
            printf("Labirent genisligini giriniz (Min:30, Max:70): ");
            scanf("%d", &genislik);
        }
        while(yukseklik < 5 || yukseklik > 15) {
            printf("Labirent yuksekligini giriniz (Min:5, Max:15): ");
            scanf("%d", &yukseklik);
        }

        /* Haritayi Sifirla */
        for(y=0; y<MAX_YUKSEKLIK; y++) {
            for(x=0; x<MAX_GENISLIK; x++) {
                harita[y][x] = BOS;
                cozumYolu[y][x] = 0;
            }
        }

        /* AYARLAR */
        pX = 1; pY = yukseklik - 2;
        hedefX = genislik - 2; hedefY = 1;
        harita[pY][pX] = YOL;
        
        oyunDevam = TRUE;
        yenidenBoyutlandir = FALSE;
        mevcutMod = MOD_CIZIM;
        sonAdimSayisi = 0;

        system("cls");
        imleciGizle();

        /* --- OYUN DONGUSU --- */
        while (oyunDevam) {
            
            ekraniCiz(genislik, yukseklik, pX, pY, mevcutMod, sonAdimSayisi);

            if (_kbhit()) { 
                tus = _getch();

                if (tus == 0) {
                    tus = _getch(); 
                    
                    if (tus == 59 || tus == 60 || tus == 61) {
                        if (tus == 59) mevcutMod = MOD_CIZIM;   
                        if (tus == 60) mevcutMod = MOD_SILME;   
                        if (tus == 61) mevcutMod = MOD_SERBEST; 
                        
                        for(y=0; y<MAX_YUKSEKLIK; y++) for(x=0; x<MAX_GENISLIK; x++) cozumYolu[y][x] = 0;
                        sonAdimSayisi = 0; 

                        imleciTasi(0, yukseklik + 6);
                        for(i=0; i<genislik+60; i++) printf(" ");
                    }
                    
                    if (tus == 62) mevcutMod = MOD_DUVAR;   /* F4 */
                    
                    /* F5: KAYDET */
                    if (tus == 63) { 
                        system("cls");
                        renkDegis(RENK_SARI);
                        printf("\n--- LABIRENTI KAYDET ---\n");
                        renkDegis(RENK_BEYAZ);
                        printf("Kaydedilecek dosya ismini giriniz (Orn: harita.txt)\n");
                        renkDegis(RENK_KIRMIZI);
                        printf("Iptal etmek icin ESC tusuna basin.\n\n");
                        renkDegis(RENK_BEYAZ);
                        printf("Dosya Adi: ");
                        
                        islemSonucu = metinGiris(dosyaAdi, 49);
                        
                        if (islemSonucu == TRUE) {
                            kayitYapilsin = TRUE;
                            
                            /* Dosya var mi kontrol et */
                            kontrolDosyasi = fopen(dosyaAdi, "r");
                            if (kontrolDosyasi != NULL) {
                                fclose(kontrolDosyasi); 
                                
                                printf("\n\n");
                                renkDegis(RENK_KIRMIZI);
                                printf("'%s' adinda bir dosya zaten var!\n", dosyaAdi);
                                printf("Ustune yazmak ister misiniz? (E/H): ");
                                
                                while(1) {
                                    kayitOnayi = _getch();
                                    
                                    if (kayitOnayi == 'e' || kayitOnayi == 'E') {
                                        kayitYapilsin = TRUE;
                                        break; 
                                    } 
                                    else if (kayitOnayi == 'h' || kayitOnayi == 'H') {
                                        kayitYapilsin = FALSE;
                                        printf("\nKayit iptal edildi.");
                                        Sleep(1000);
                                        break; 
                                    }
                                }
                            }
                            
                            if (kayitYapilsin == TRUE) {
                                dosya = fopen(dosyaAdi, "w");
                                if(dosya){
                                    fprintf(dosya, "%d %d\n", genislik, yukseklik);
                                    for(y=0;y<MAX_YUKSEKLIK;y++) for(x=0;x<MAX_GENISLIK;x++) fprintf(dosya, "%d ", harita[y][x]);
                                    fclose(dosya);
                                    
                                    renkDegis(RENK_YESIL);
                                    printf("\n\nBasariyla kaydedildi! Devam etmek icin bir tusa basin...");
                                    _getch();
                                } else {
                                    renkDegis(RENK_KIRMIZI);
                                    printf("\n\nDosya hatasi! Yazilamadi. Devam etmek icin bir tusa basin...");
                                    _getch();
                                }
                            }
                        } 
                        system("cls"); imleciGizle();
                    }

                    /* F6: YUKLE */
                    if (tus == 64) {
                        system("cls");
                        renkDegis(RENK_SARI);
                        printf("\n--- LABIRENT YUKLE ---\n");
                        renkDegis(RENK_BEYAZ);
                        printf("Yuklenecek dosya ismini giriniz (Orn: harita.txt)\n");
                        renkDegis(RENK_KIRMIZI);
                        printf("Iptal etmek icin ESC tusuna basin.\n\n");
                        renkDegis(RENK_BEYAZ);
                        printf("Dosya Adi: ");
                        
                        islemSonucu = metinGiris(dosyaAdi, 49);
                        
                        if (islemSonucu == TRUE) {
                            dosya = fopen(dosyaAdi, "r");
                            if(dosya){
                                fscanf(dosya, "%d %d", &genislik, &yukseklik);
                                for(y=0;y<MAX_YUKSEKLIK;y++) for(x=0;x<MAX_GENISLIK;x++) fscanf(dosya, "%d", &harita[y][x]);
                                fclose(dosya);
                                
                                /* Koordinatlari guncelle */
                                pX = 1; 
                                pY = yukseklik - 2;
                                hedefX = genislik - 2;
                                hedefY = 1;
                                
                                for(y=0; y<MAX_YUKSEKLIK; y++) for(x=0; x<MAX_GENISLIK; x++) cozumYolu[y][x]=0;
                                sonAdimSayisi = 0;
                                
                                renkDegis(RENK_YESIL);
                                printf("\n\nBasariyla yuklendi! Devam etmek icin bir tusa basin...");
                                _getch();
                            } else {
                                renkDegis(RENK_KIRMIZI);
                                printf("\n\nDosya bulunamadi! Devam etmek icin bir tusa basin...");
                                _getch();
                            }
                        }
                        system("cls"); imleciGizle();
                    }

                    /* F7: TEMIZLE */
                    if (tus == 65) {
                        system("cls");
                        renkDegis(RENK_KIRMIZI);
                        printf("\n!!! DIKKAT !!!\n");
                        renkDegis(RENK_BEYAZ);
                        printf("Tum cizimi silmek istedigine emin misin? (E/H): ");
                        
                        silmeOnayi = _getch();
                        if (silmeOnayi == 'e' || silmeOnayi == 'E') {
                            for(y=0;y<MAX_YUKSEKLIK;y++) for(x=0;x<MAX_GENISLIK;x++) { harita[y][x]=BOS; cozumYolu[y][x]=0; }
                            pX=1; pY=yukseklik-2; harita[pY][pX]=YOL; mevcutMod=MOD_CIZIM;
                            sonAdimSayisi = 0; 
                            printf("\n\nTemizlendi. Devam icin tusa basin...");
                            _getch();
                        }
                        system("cls"); imleciGizle();
                    }

                    /* --- F8: BFS COZUCU --- */
                    if (tus == 66) { 
                        
                        mevcutMod = MOD_TARAMA;
                        ekraniCiz(genislik, yukseklik, pX, pY, mevcutMod, 0);

                        for(y=0; y<yukseklik; y++) {
                            for(x=0; x<genislik; x++) {
                                cozumYolu[y][x] = 0; 
                                ziyaret[y][x] = 0;
                                parentX[y][x] = -1;
                                parentY[y][x] = -1;
                            }
                        }

                        bas = 0; son = 0;
                        kuyruk[son].x = 1; 
                        kuyruk[son].y = yukseklik - 2;
                        son++;
                        ziyaret[yukseklik-2][1] = 1;
                        yolBulundu = FALSE;

                        while(bas < son) {
                            cx = kuyruk[bas].x;
                            cy = kuyruk[bas].y;
                            bas++;
                            
                            imleciTasi(cx + 1, cy + 1); 
                            renkDegis(RENK_SARI);
                            printf("*");

                            if (GetKeyState(VK_SPACE) & 0x8000) {
                                while(GetKeyState(VK_SPACE) & 0x8000); 
                                while(!(GetKeyState(VK_SPACE) & 0x8000)); 
                                while(GetKeyState(VK_SPACE) & 0x8000); 
                            }
                            Sleep(20); 

                            if (cx == hedefX && cy == hedefY) {
                                yolBulundu = TRUE;
                                break;
                            }

                            for(i=0; i<4; i++) {
                                nx = cx + komsular[i][0];
                                ny = cy + komsular[i][1];

                                if (nx >= 0 && nx < genislik && ny >= 0 && ny < yukseklik) {
                                    if (harita[ny][nx] == YOL && ziyaret[ny][nx] == 0) {
                                        ziyaret[ny][nx] = 1;
                                        parentX[ny][nx] = cx;
                                        parentY[ny][nx] = cy;
                                        
                                        kuyruk[son].x = nx;
                                        kuyruk[son].y = ny;
                                        son++;
                                    }
                                }
                            }
                        }

                        if (yolBulundu) {
                            yolUzunlugu = 0;
                            tempX = hedefX;
                            tempY = hedefY;
                            
                            while(tempX != -1 && tempY != -1) {
                                yolListesi[yolUzunlugu].x = tempX;
                                yolListesi[yolUzunlugu].y = tempY;
                                yolUzunlugu++;
                                cx = parentX[tempY][tempX];
                                cy = parentY[tempY][tempX];
                                tempX = cx;
                                tempY = cy;
                            }

                            for(i = yolUzunlugu - 1; i >= 0; i--) {
                                cx = yolListesi[i].x;
                                cy = yolListesi[i].y;
                                cozumYolu[cy][cx] = 1; 
                                
                                imleciTasi(cx + 1, cy + 1);
                                renkDegis(RENK_YESIL);
                                printf("*");
                                
                                if (GetKeyState(VK_SPACE) & 0x8000) {
                                    while(GetKeyState(VK_SPACE) & 0x8000); 
                                    while(!(GetKeyState(VK_SPACE) & 0x8000)); 
                                    while(GetKeyState(VK_SPACE) & 0x8000); 
                                }
                                Sleep(40); 
                            }
                            
                            mevcutMod = MOD_COZUM_BITTI;
                            sonAdimSayisi = yolUzunlugu; 
                            ekraniCiz(genislik, yukseklik, pX, pY, MOD_COZUM_BITTI, sonAdimSayisi);
                            
                        } else {
                            imleciTasi(0, yukseklik + 6);
                            for(i=0; i<genislik+40; i++) printf(" "); 
                            
                            imleciTasi(0, yukseklik + 6);
                            printf(">> ");
                            renkDegis(RENK_KIRMIZI);
                            printf("Labirentin cikisi bulunamadi lutfen labirenti duzenleyip tekrar deneyiniz");
                            
                            Beep(300, 300);
                            _getch();
                            
                            imleciTasi(0, yukseklik + 6);
                            for(i=0; i<genislik+60; i++) printf(" ");
                            
                            mevcutMod = MOD_CIZIM;
                        }
                    }

                    /* --- F9: RASTGELE --- */
                    if (tus == 67) {
                        mevcutMod = MOD_CIZIM;
                        sonAdimSayisi = 0;
                        
                        for(y=0; y<MAX_YUKSEKLIK; y++) for(x=0; x<MAX_GENISLIK; x++) cozumYolu[y][x] = 0;
                        
                        rastgeleLabirentOlustur(genislik, yukseklik);
                        pX = 1; pY = yukseklik - 2;
                    }
                    
                    /* --- F10: TEKRAR BOYUTLANDIR --- */
                    if (tus == 68) {
                        yenidenBoyutlandir = TRUE;
                        oyunDevam = FALSE; 
                    }
                }
                else if (tus == 8) { 
                    if (mevcutMod == MOD_SILME) harita[pY][pX] = BOS;
                }
                else if (tus == 27) { /* ESC */
                    oyunDevam = FALSE;
                    programAcik = FALSE; 
                }
                else if (tus == -32 || tus == 224) { 
                    tus = _getch(); 
                    if (tus == 72 && pY > 0) pY--; 
                    if (tus == 80 && pY < yukseklik - 1) pY++; 
                    if (tus == 75 && pX > 0) pX--; 
                    if (tus == 77 && pX < genislik - 1) pX++; 
                    if (mevcutMod == MOD_CIZIM) harita[pY][pX] = YOL;
                }
            }
            Sleep(30);
        }
    }
    
    system("cls");
    renkDegis(RENK_BEYAZ);
    printf("Cikis yapildi.\n");
    return 0;
}
