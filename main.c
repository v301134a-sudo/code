
#include <stdio.h>
#include <stdlib.h>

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

int moveHead(Map *map, Position *head, int dx, int dy) {

    int newX = head->x + dx;
    int newY = head->y + dy;
    
    if (isInsideMap(map,newX,newY) == 0) {
        return 0;
    }

    // Step 1: Clear the old head position
    map->cells[head->y*map->width+ head->x] = '.';


    // Step 2: Update head.x and head.y
    // Hint: head->x += dx;
    head->x += dx;
    head->y += dy;


    // Step 3: Place the head at the new position
    map->cells[head->y*map->width+ head->x] = 'O';
    
    return 1;
}



void destroyMap(Map *map) {

    // Step 1: Free allocated memory
    free(map->cells);


    // Step 2: Set cells to NULL
    map->cells=NULL;

}


int main() {
    Map map;
    Position head;

    if (createMap(&map, 12, 8) == 0) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    head.x = 5;
    head.y = 3;

    // Step 1: Place the snake head at its initial position
    map.cells[head.y*map.width+ head.x] = 'O';

    // Step 2: Print the initial map
    printMap(&map);

    printf("\nAfter moving right:\n");

    // Step 3: Clear the old head position
    // Step 4: Move the head one cell to the right
    // Step 5: Place the head at its new position
    moveHead(&map, &head, 1, 0);
    

    // Step 6: Print the updated map
    printMap(&map);

    destroyMap(&map);


    return 0;
}