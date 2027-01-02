#include <bits/time.h>
#include <linux/limits.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>


typedef struct {
    int height;
    int width;
    char *cells;

}Map;

typedef struct {
    int x;
    int y;

} Position;

void printMap(const Map *map) {

    for (int y=0; y < map->height; y++) {

        for (int x=0; x < map->width; x++) {
            printf("%c",map->cells[y*map->width+ x]);
        
        }
        printf("\n");

    }

}

void initMap(Map *map) {

    for (int y=0; y < map->height; y++) {

        for (int x=0; x < map->width; x++) {
            map->cells[y*map->width+ x]='.';        
        }

    }

}

int createMap(Map *map, int width, int height) {

    // Step 1: Assign width and height
    map->width=width;
    map->height=height;



    // Step 2: Allocate memory using malloc
    map->cells= malloc(map->width*map->height*sizeof(char));


    // Step 3: Check whether malloc succeeded
    // Return 0 if it failed
    if (map->cells == NULL) {
        return 0;
    }


    // Step 4: Initialize the map using initMap()
    initMap(map);


    // Step 5: Return 1 if successful
    return 1;

}

int isInsideMap(const Map *map, int x, int y) {

    // Step 1: Check whether x is outside the map
    if (x < 0 || map->width <= x) {
        return 0;
    }

    // Step 2: Check whether y is outside the map
    else if (y < 0 || map->height <= y) {
        return 0;
    }

    // Step 3: Position is valid
    else {
        return 1;
    } 
}

typedef struct {
    Position *body;
    int length;
} Snake;

void drawSnake(Map *map, const Snake *snake) {

    // Step 1: Visit every snake segment
    // Step 2: Get each segment's x and y

    // Step 3: Draw the head as 'O'
    //         and the body as 'o'
    for (int i=0; i<snake->length; i++) {

        if (i == 0) {
            // Draw 'O'
            map->cells[snake->body[i].y* map->width + snake->body[i].x]='O';
        }

        else {
            // Draw 'o'
            map->cells[snake->body[i].y* map->width + snake->body[i].x]='o';
        }
    
    }

}

void drawFood(Map *map, const Position *food) {
    map->cells[food->y*map->width +food->x] = '*';

}

void drawObstacles(Map *map, const Position *obstacles, int count) {

    for (int i = 0; i < count; i++) {

        int x = obstacles[i].x;
        int y = obstacles[i].y;

        map->cells[y* map->width + x ]= '#';
    }

}

int moveSnake(const Map *map, Snake *snake, int dx, int dy) {

    int newX = snake->body[0].x+dx;
    int newY = snake->body[0].y+dy;

    // Step 1: Check wall collision
    if (isInsideMap(map, newX, newY)==0) {
        return 0;
    }

    // Step 2: Move body segments
    for (int i = snake->length -1; i>0; i--) {
        snake->body[i] = snake->body[i -1];
    }

    // Step 3: Move the head
    snake->body[0].x = newX;
    snake->body[0].y = newY;

    // Step 4: Return success
    return 1;
}

int isSelfCollision(const Snake *snake) {

    for (int i = 1; i < snake->length; i++) {

        if ((snake->body[0].x == snake->body[i].x) && (snake->body[0].y== snake->body[i].y)) {
            return 1;
        }
    }
    return 0;
}

int isOnObstacle(const Position *obstacles, int count, int x, int y) {

    for (int i = 0; i < count; i++) {

        if ((x == obstacles[i].x) && (y == obstacles[i].y)) {

            return 1;
        }
    }

    return 0;
}

int isFoodSurrounded(const Map *map, const Position *obstacles, int obstacleCount, int x, int y) {

    int blocked = 0;

    // 上方
    if (y == 0 ||isOnObstacle(obstacles, obstacleCount, x, y-1) == 1) {
        blocked++;
    }

    // 下方：你自己完成
    if (y == map->height-1 ||isOnObstacle(obstacles, obstacleCount, x, y+1) == 1) {
        blocked++;
    }

    // 左方：你自己完成
    if (x == 0 ||isOnObstacle(obstacles, obstacleCount, x-1, y) == 1) {
        blocked++;
    }

    // 右方：你自己完成
    if (x == map->width-1 ||isOnObstacle(obstacles, obstacleCount, x+1, y) == 1) {
        blocked++;
    }

    return blocked > 2;
}

int isOnSnake(const Snake *snake, int x, int y) {

    for (int i = 0; i < snake->length; i++) {

        if ((x == snake->body[i].x) && (y== snake->body[i].y)) {
            
            return 1;
        }
    }

    return 0;
}

int willHitSelf(const Snake *snake, int nextX, int nextY) {

    for (int i = 1; i < snake->length - 1; i++) {

        // 如果下一格與第 i 節蛇身重疊
        // return 1;
        if (nextX == snake->body[i].x && nextY ==snake->body[i].y) {
            return 1;
        
        }
    }

    return 0;
}

void useExtraLife(int *extraLives, int *gameStarted, int *dx, int *dy, int *turnLocked) {

    // 消耗一條生命
    *extraLives=*extraLives -1;

    // 停止遊戲自動移動
    *gameStarted=0;

    // 清除移動方向
    *dx =0;
    *dy =0;

    // 解除方向鎖定
    *turnLocked =0;

}

int isInitialSafeZone(const Snake *snake, int x, int y) {
    // 取得蛇頭座標
    
    int headX = snake->body[0].x;
    int headY = snake->body[0].y;
    
    // 使用 Manhattan Distance
    
    // 位於蛇頭或上下左右一格時回傳 1
    if ((abs(x - headX) + abs(y - headY)) <= 1) {
        return 1;
    
    }

    // 否則回傳 0
    else {
        return 0;
    }
}

int generateFood(const Map *map, const Snake *snake, Position *food, const Position *obstacle, int count, int initialGeneration) {

    int validCount = 0;

    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            // 如果 (x, y) 是合法食物位置
            // validCount++;
            if (isOnSnake(snake, x, y) == 0 && isOnObstacle(obstacle, count, x, y) == 0 
            && (isInitialSafeZone(snake, x, y)==0 || initialGeneration ==0) 
            && isFoodSurrounded(map, obstacle, count, x, y)==0) {
                validCount++;
            
            }
        }
    }

    if (validCount ==0) {
        return 0;
    
    }

    else {
        int chosen = rand() % validCount;
        int current = 0;

        for (int y=0; y<map->height; y++) {
            for (int x=0; x< map->width; x++) {
                if (isOnSnake(snake, x, y) == 0 && isOnObstacle(obstacle, count, x, y) == 0 
                && (isInitialSafeZone(snake, x, y)==0 || initialGeneration ==0) 
                && isFoodSurrounded(map, obstacle, count, x, y)==0) {
                    
                    if (current == chosen) {
                        food->x =x;
                        food->y =y;
                    
                        return 1;
                    }
                    current++;
            
                }

            }
        
        }

    }

    return 0;

}

int generateObstacles(const Map *map, const Snake *snake, const Position *food, Position *obstacles, int count,int foodExists) {

    if (count > (map->height* map->width - snake->length -1)) {

        return 0;
    }

    for (int i = 0; i < count; i++) {

        do {

            obstacles[i].x = rand() % map->width;
            obstacles[i].y = rand() % map->height;

        } while (isOnObstacle(obstacles, i, obstacles[i].x, obstacles[i].y)== 1 
        || isOnSnake(snake, obstacles[i].x, obstacles[i].y)==1 
        || (foodExists ==1 && obstacles[i].x == food->x && obstacles[i].y == food->y)
        || isInitialSafeZone(snake, obstacles[i].x, obstacles[i].y) ==1);

    }

    return 1;
}

int resetGame(Map *map, Snake *snake, Position *food,Position *obstacles, int obstacleCount) {

    snake->length = 1;
    snake->body[0].x = map->width / 2;
    snake->body[0].y = map->height / 2;

    if ((generateObstacles(map, snake, food, obstacles, obstacleCount,0)== 0)) {
        
        return 0;
    }

    if (generateFood(map, snake, food, obstacles, obstacleCount, 1)== 0) {
        
        return 0;
    }


    initMap(map);
    drawSnake(map, snake);
    drawFood(map, food);
    drawObstacles(map, obstacles, obstacleCount);

    return 1;
}

void destroyMap(Map *map,Snake*snake) {

    // Step 1: Free allocated memory
    free(map->cells);


    // Step 2: Set cells to NULL
    map->cells=NULL;

    free(snake->body);
    snake->body = NULL;

}

int main() {
    Map map;

    int height;
    int width;

    printf("Enter width and height: \n");

    if (scanf("%d%d",&width,&height)!= 2) {
        printf("Please enter the number!\n");
        return 1;
    
    }

    if (height <5 || width <5 || height>30 || width >30) {
        printf("Width and height must be between 5 and 30!\n");
        return 1;
    
    }

    if (createMap(&map, width, height) == 0) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    Snake snake;

    snake.length = 1;

    snake.body = malloc(map.width * map.height * sizeof(Position));

    if (snake.body == NULL) {
        destroyMap(&map,&snake);
        printf("Snake allocation failed!\n");
        return 1;
    }


    snake.body[0].x = map.width/2;
    snake.body[0].y = map.height/2;
    

    Position obstacles[3];
    Position food;
    int obstacleCount = 3;

    int gameRunning = 1;
    int foodavailable = 1;

    int dx = 0;
    int dy = 0;

    int gameStarted = 0;

    int turnLocked = 0;


    struct termios original;
    struct termios modified;

    fd_set readfds;
    struct timeval timeout;

    if (tcgetattr(STDIN_FILENO, &original) == -1) {

        perror("tcgetattr");

        destroyMap(&map, &snake);

        return 1;

    }


    modified = original;
    modified.c_lflag &= ~(ICANON | ECHO);

    if (tcsetattr(STDIN_FILENO, TCSANOW, &modified) == -1) {

        perror("tcsetattr");
        tcsetattr(STDIN_FILENO, TCSANOW, &original);

        destroyMap(&map, &snake);

        return 1;

    }

    struct timespec lastMove;
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &lastMove);
   
    int isPaused = 0;

    int initialGrowthDone = 0;

    int programRunning = 1;

    int extraLives = 0;

    // speed booster
    double moveInterval = 0.5;
    int speedBoostActive = 0;

    struct timespec speedBoostStart;
    struct timespec pauseStart;

    struct timespec resumeTime;



    while (programRunning == 1) {

        if (resetGame(&map, &snake, &food, obstacles, obstacleCount) == 0) {
    
            printf("Failed to reset game!\n");
            programRunning = 0;
            break;
        }

        printf("\033[H\033[2J");
        printMap(&map);
        fflush(stdout);

        gameRunning = 1;
        dx=0;
        dy=0;
        gameStarted=0;
        turnLocked=0;
        initialGrowthDone=0;
        isPaused=0;
        foodavailable=1;
        moveInterval = 0.5;
        speedBoostActive = 0;
        extraLives = 0;



        while (gameRunning) {

            // Step 1: Read direction
            // 1. Reset fd_set
            FD_ZERO(&readfds);    

            FD_SET(STDIN_FILENO, &readfds);

            // 2. Set timeout to 0.01 seconds

            timeout.tv_sec = 0;
            timeout.tv_usec = 10000;

            // 3. Call select()
            int result = select(STDIN_FILENO+1, &readfds, NULL, NULL, &timeout);


            // Step 2: Convert direction to dx, dy
            int newDx = dx;
            int newDy = dy;


            // Step 3: Move the snake
            if (result > 0) {

                int direction = getchar();

                if (direction == 'q' || direction == EOF) {
                    
                    programRunning =0;
                    break;
                }

                else if (direction == 'p') {
                    isPaused = !(isPaused);

                    if (isPaused == 1) {
                        
                        clock_gettime(CLOCK_MONOTONIC, &pauseStart);
                
                    }
                    else {
                        clock_gettime(CLOCK_MONOTONIC, &lastMove);
                        clock_gettime(CLOCK_MONOTONIC, &resumeTime);

                        if (speedBoostActive == 1) {

                            speedBoostStart.tv_sec += resumeTime.tv_sec - pauseStart.tv_sec;

                            speedBoostStart.tv_nsec += resumeTime.tv_nsec - pauseStart.tv_nsec;

                            // TODO：處理 tv_nsec >= 1000000000 的進位
                            if (speedBoostStart.tv_nsec >=1000000000) {
                                speedBoostStart.tv_nsec -=1000000000;
                                speedBoostStart.tv_sec +=1;

                            }

                            // TODO：處理 tv_nsec < 0 的借位
                            if (speedBoostStart.tv_nsec<0) {
                                speedBoostStart.tv_sec -=1;
                                speedBoostStart.tv_nsec +=1000000000;
                            
                            }
                        }
                    }
            
                }

                switch (direction) {
                    case 'w':
                    newDx = 0;
                    newDy = -1;
                    break;

                    case 's':
                    newDx = 0;
                    newDy = 1;
                    break;

                    case 'a':
                    newDx =-1;
                    newDy =0;
                    break;

                    case 'd':
                    newDx =1;
                    newDy = 0;
                    break;

                    case 'b':

                    break;
                
                    case 'p':
                    break;

                    

                    default:
                    break;

                }

            }

            else if (result < 0) {

                perror("select");
                programRunning = 0;
                break;

            }

            if (gameStarted ==0 && isPaused==0 && (newDx != 0 || newDy != 0)) {
                gameStarted = 1;

                clock_gettime(CLOCK_MONOTONIC, &lastMove);
            

            }

            if (turnLocked ==0 && isPaused==0 && gameStarted == 1) {
                if (!((dx + newDx) == 0 && (dy + newDy)== 0)) {
                    if (!(newDx == dx && newDy == dy)) {

                        dx = newDx;
                        dy = newDy;
                        turnLocked = 1;
                    }
            
                }
        
            }

            clock_gettime(CLOCK_MONOTONIC, &now);

            double elapsed =(now.tv_sec - lastMove.tv_sec)+ (now.tv_nsec - lastMove.tv_nsec) / 1000000000.0;
            if (speedBoostActive == 1 && isPaused== 0) {

                double boostElapsed = (now.tv_sec - speedBoostStart.tv_sec )+(now.tv_nsec - speedBoostStart.tv_nsec) / 1000000000.0;

                if (boostElapsed >= 5.0) {
                    moveInterval = 0.5;
                    speedBoostActive = 0;
                }
            }

            if (elapsed >= moveInterval && isPaused ==0 && gameStarted ==1) {

                //Save the tail before moving
                Position oldTail = snake.body[snake.length - 1];

                int nextX = snake.body[0].x + dx;
                int nextY = snake.body[0].y + dy;

                if (isInsideMap(&map, nextX, nextY)==0) {

                    if (extraLives >0) {

                        useExtraLife(&extraLives, &gameStarted, &dx, &dy, &turnLocked);

                        printf("Oops! Cherish life.\n");
                    
                    }

                    else {
                        printf("Game Over! You hit the wall.\n");
                        gameRunning =0;
                    }
                
                }


                // Step 4: If collision occurs, set gameRunning to 0


                else if (isOnObstacle(obstacles, obstacleCount, nextX, nextY)==1) {

                    if (extraLives >0) {

                        useExtraLife(&extraLives, &gameStarted, &dx, &dy, &turnLocked);

                        printf("Oops! Cherish life.\n");
                    
                    }

                    else {

                        printf("Game Over! You hit the obstacle.\n");
                        gameRunning =0;
                    }        
                }

                else if (willHitSelf(&snake, nextX, nextY) == 1) {

                    if (extraLives >0) {

                        useExtraLife(&extraLives, &gameStarted, &dx, &dy, &turnLocked);

                        printf("Oops! Cherish life.\n");
                    
                    }

                    else {

                        // Self collision
                        printf("Game Over! You hit yourself.\n");
                        gameRunning = 0;
                    }
            
                }
        
                else {

                    moveSnake(&map, &snake, dx, dy);

                    if (initialGrowthDone == 0) {
                        // 將 oldTail 加入 snake.body
                        // snake.length 增加 1
                        // initialGrowthDone 設成 1
                        snake.body[snake.length] = oldTail;
                        snake.length++;

                        initialGrowthDone = 1;

                    }

                    // Step 1: Check if the snake eats food
            
                    if ((snake.body[0].x ==food.x) &&(snake.body[0].y == food.y)) {

                        if (snake.length < map.height* map.width - obstacleCount) {

                            snake.body[snake.length] = oldTail;
                            snake.length++;
                    
                            printf("Food eaten! Length: %d\n",snake.length);

                            int boosterType = rand() % 4;

                            switch (boosterType) {
                                case 0:
                                    // 沒有 Booster
                                    break;

                                case 1:
                                    
                                    // 在這裡啟動 Speed Booster
                                    speedBoostActive=1;
                                    moveInterval=0.25;
                                    clock_gettime(CLOCK_MONOTONIC, &speedBoostStart);                                    

                                    break;

                                case 2:
                                    // 預留 Size Reducer
                                    if (snake.length >= 4) {
                                        snake.length -=2;
                                    
                                    }
                                    else if (snake.length == 3) {
                                        snake.length=2;
                                    
                                    }

                                    break;

                                case 3:
                                    // 預留 Extra Life
                                    if (extraLives < 3) {

                                        extraLives++;
                                    
                                    }
                                    break;
                            }

                            // After the snake grows
            
                            if (generateFood(&map, &snake, &food, 
                                obstacles, obstacleCount, 0)==0) {

                                printf("Secret Achievement: [How did we get here?]\n");
                        
                                foodavailable=0;
                                gameRunning =0;
                    
                            }
                
                        }

                    }
    
                    // Step 2: Redraw the map
                    initMap(&map);
                    drawSnake(&map, &snake);
                    if (foodavailable==1) {
                        drawFood(&map, &food);
            
                    }

                    drawObstacles(&map, obstacles, obstacleCount);

                    printf("\033[H\033[2J");

                    printMap(&map);
                    printf("Extra lives: %d\n",extraLives);
                    if (speedBoostActive ==1 ) {
                        printf("Speed Boost ACTIVE\n");
                    
                    }
                    else {
                        printf("Normal Speed\n");
                    }
                    turnLocked = 0;
                
                    fflush(stdout);
                
                }
        
                lastMove = now;

            }


        }

        if (programRunning == 0) {
            break;
        }

        int wanted;

        do {
            printf("Press [r] to retry or [q] to quit: \n");
            fflush(stdout);

            wanted = getchar();
            
            if (wanted == 'q' || wanted == EOF) {
            
                programRunning = 0;
            }

        } while (wanted != 'r' && wanted != 'q' && wanted != EOF);
    
    }


    if (tcsetattr(STDIN_FILENO, TCSANOW, &original) == -1) {
        perror("tcsetattr restore");
    
    }

    destroyMap(&map,&snake);


    return 0;
}