#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>


int main(int argc, char *argv[])
{
    if (argc != 2) {

        printf(" Usage : %s < file name >\n" , argv[0]);
        return 1;

    }

    int source = open(argv[1], O_RDONLY);
    if(source == -1){

        perror("Error opening file");
        return 1;

    }

    char c;
    char G;

    //Status
    char statusG;
    read(source, &statusG, 1);

    // Buffering with width and height
    int wIdx = 0, hIdx = 0;
    char w[wIdx], h[hIdx];
    

    // Reading width
    while (read(source, &c, 1) > 0 && c != ' '){

        w[wIdx++] = c;

    }

    while (read(source, &c, 1) > 0 && c !='\n'){

        h[hIdx++] = c;

    }

    // Mannually convertion
    int finalw = 0;
    for(int i=0; i < wIdx; i++){

        finalw = finalw * 10 + (w[i] - '0');

    }

    int finalh = 0;
    for(int j=0; j < hIdx; j++){

        finalh = finalh * 10 + (h[j] - '0');

    }

    printf("This is the Map Dimentions: %d * % d\n", finalw, finalh);

    char grid[finalh][finalw];

    for(int i=0; i < hIdx; i++){
        for(int j=0; j < wIdx; j++){

            //take each 
            int cIdx = 0;
            char CurrG[cIdx];

            while (read(source, &G, 1) > 0 ){
                
                if (G == ' ' && G == '\n'){

                    if ( G == ' ' || G == '\n') {
                        if (cIdx == 0) continue;
                        break;
                    }
                    CurrG[cIdx++] = G; 
            }
        }

            // conveert into integer
            int curr_char_final = 0;
            for(int i=0; i < cIdx; i++){

                curr_char_final = curr_char_final * 10 + (CurrG[i] - '0');

            }

            grid[i][j] = curr_char_final;

            close(source);
            return 0;
        }
    }



}



// Funtion to move the player
    void movePlayer(int h, int w, char grid[h][w], int *px, int *py, char move) {
        int oldX = *px;
        int oldY = *py;
        int newX = *px, newY = *py;

        if ( move == 'w' && *px > 0) newX--;
        else if (move == 's' && *py < h - 1) newX++;
        else if (move == 'a' && *py > 0) newY--;
        else if (move == 'd' && *py < w - 1) newY++;

        if (grid[newX][newY] != 0){

            grid[oldX][oldY] = 1;

            *px = newX;
            *py = newY;

            grid[*px][*py] = 2;

        }
    }