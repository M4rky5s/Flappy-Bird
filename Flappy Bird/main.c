#include <stdio.h>
#include <stdlib.h>
#include <windows.h>                /// Šitas binaries radau internete
#include <string.h>
#include <time.h>

#define xSize       32
#define ySize       16
#define pipeCount   3
#define qKey        0x51                /// Kodas Q raidei
#define Green       "\e[32m"          /// ANSI kodas žaliam outputui
#define Yellow      "\e[33m"         /// ANSI kodas geltonam outputui
#define NC          "\e[0m"              /// ANSI kodas nespalvotam outputui

typedef struct
{
    int x;
    int y;
}PIX;

PIX bird;
PIX pipes[3];



void Draw() /// Funkcija skirta nupiešti žaidima priklausomai nuo objektų pozicijų
{
    char buff[5000];                // Kintamasis laiko buffery, kurį paskui nupieš
    strcpy(buff, "\e[17A");
    for(int y = 0; y <= ySize; y++) // Loopina per kiekvieną eilutę
    {
        for(int x = 0; x <= xSize; x++) // Loopina per kiekvieną stulpelį
        {
            if(y == 0 || y == ySize || x == 0 || x == xSize) // Čia if'as nupiešia ekrano kraštus
            {
                strcat(buff, NC "[]");
                continue; // Pereina į kitą stulpelį
            }

            for(int i = 0; i < pipeCount; i++)  // Loopas po kiekvieno pipe'o
            {
                if(pipes[i].x >= x - 1 && pipes[i].x <= x + 1 && (pipes[i].y == y + 3 || pipes[i].y == y - 3))
                {
                    strcat(buff, Green "[]");
                    goto bottom; // skipina visus likusius testus
                }
                else if(pipes[i].x == x - 1 && pipes[i].y == y - 4)     // Piešia viršutinio pipe'o apatinę dalį ir apatinio pipe'o viršutinę dalį
                {
                    strcat(buff, Green "]/");
                    goto bottom;
                }
                else if(pipes[i].x == x && (pipes[i].y <= y - 4 || pipes[i].y >= y + 4))         // Piešia pipe'o šoną
                {
                    strcat(buff, Green"][");
                    goto bottom;
                }
                else if(pipes[i].x == x + 1 && pipes[i].y == y - 4)     // Piešia apatinio pipe'o kairyjį kampą
                {
                    strcat(buff, Green"\\[");
                    goto bottom;
                }
                else if
                (pipes[i].x == x -1 && pipes[i].y == y + 4)             // Piešia viršutinio pipe'o dešinyjį kampą
                {
                    strcat(buff, Green "]\\");
                    goto bottom;
                }
                else if
                (pipes[i].x == x +1 && pipes[i].y == y + 4)             // Piešia viršutinio pipe'o kairyjį kampą
                {
                    strcat(buff, Green "/[");
                    goto bottom;
                }
                 else if(pipes[i].x == x +1 && (pipes[i].y <= y -5 || pipes[i].y >= y +5)) // Nupiešia kairę pusę pipe'o
                {
                    strcat(buff, Green " [");
                    goto bottom;
                }
                else if(pipes[i].x == x -1 && (pipes[i].y <= y -5 || pipes[i].y >= y +5))   // Piešia dešinę pusę pipe'o
                {
                    strcat(buff, Green "] ");
                    goto bottom;
                }
            }
            /// Piešia paukštį
            if(bird.y == y && bird.x == x)
            {
                strcat(buff, Yellow ")>");
            }
            else if(bird.y == y && bird.x == x + 1)
            {
                strcat(buff, Yellow "_(");
            }
            else if(bird.y == y && bird.x == x + 2)
            {
                strcat(buff, Yellow " _");
            }
            else if(bird.y == y - 1 && bird.x == x)
            {
                strcat(buff, Yellow ") ");
            }
            else if(bird.y == y - 1 && bird.x == x + 1)
            {
                strcat(buff, Yellow "__");
            }
            else if(bird.y == y - 1 && bird.x == x + 2)
            {
                strcat(buff, Yellow " \\");
            }
            else
            {
                strcat(buff, NC " ");
            }
            bottom:;             // Čia pažymeta vieta iki kur ateina nukreiptas pointeris kreipiantis į "goto bottom"
        }
        strcat(buff, "\n");
    }
    printf(buff);              // Nupiešia visą kodą parašytą viršui
}

void Pipes()
{
    for(int i=0; i<pipeCount; i++)
    {
        if(pipes[i].x == -1)
        {
            // Cia jeigu i = 0, tai nustato vamzdziu reiksmes vis tokias, kad gautusi vienodi tarpai tarp gretimu vamzdziu
            (i == 0) ? (pipes[i].x = pipes[2].x +15) : (pipes[i].x = pipes[i - 1].x +15);
            pipes[i].y = (rand()%7) +5;     // random parenka vamzdzio y skaiciu nuo 5 iki 11
        }
    }
}

void HitTest()
{
    if(bird.y == 15)    // Čia jeigu paukštis nukrenta
    {
        exit(0);
    }

    for(int i = 0; i < pipeCount; i++)      // Jeigu paukštis paliečia pipe'ą
    {
        if((bird.x - 2 < pipes[i].x + 2) && (bird.x > pipes[i].x - 2) && ((bird.y < pipes[i].y - 2) || (bird.y > pipes[i].y + 1)))
        {
            exit(0);
        }
    }
}
int main ()
{
    srand(time(NULL));
    system("title \"Flappy Bird\"");

    bird.x = 10;        // Paukščio pradinę pozicija prieš pradedant žaist
    bird.y = 10;

    for(int i=0; i < pipeCount; i++)
    {
        pipes[i].x = 25 + 15 * i;           // Nustato pipe'o atstumus ant X ašies tokias, kad butu tarp visu pipe'ų vienodos
        pipes[i].y = (rand()%7) + 5;        // Nustato Y ašies pipe'o random numerius, kad butu tarpai pralysti pauksčiui ne toje pačioje linijoje
    }

    int frame = 0;              // Kintamasis kuris saugo pereitus frame

    printf("Press UP to jump and Q to quit.\n");    // Instrukcija

    for(int i = 0; i <= ySize; i++)
    {
        printf("\n");
    }
    Draw();

    system("pause>nul");        // Neprasideda žaidimas iki tol, kol žaidėjas nieko nepaspaudė

    while(1)
    {
        if(GetAsyncKeyState(VK_UP))     // Jeigu žaidėjas paspaudžia up arrow key
        {
            bird.y -= 2;
        }
        if(GetAsyncKeyState(qKey))      // Jeigu žaidėjas paspaudžia Q
        {
            break;
        }
        if(frame == 2)              // Jeigu trečias frame, tai paukštis nukrenta per 1 pixelį ir pipe'ai pasislenka į priekį
        {
            bird.y++;
            for(int i = 0; i  < 3; i++)
            {
                pipes[i].x--;
            }
            frame = 0;              // Nununlina frame'us
        }
        HitTest();
        Draw();
        Pipes();
        frame++;
        Sleep(100);
    }
    return 0;
}
