/**
 * @file musicapp.cpp
 * @brief Implements the main menu, authentication menu, and submenus for the music application.
 *
 * This file contains the logic for displaying menus, navigating between different
 * functionalities like search, playlists, recommendations, and handling user authentication.
 */
#include <stdio.h>
#include <stdlib.h>
#include "../../musicapp/header/musicapp.h"
#include "../../music/header/music.h"

#ifdef _WIN32
 /**
  * @brief Moves the console cursor to the specified position (Windows).
  *
  * @param x The column number (horizontal position).
  * @param y The row number (vertical position).
  * @return Always returns 0.
  */
int gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    return 0;
}

/**
 * @brief Reads a single character from the console without echoing it (Windows).
 *
 * @return The character read from the console.
 */
int getch() {
    return _getch();
}

/**
 * @brief Clears the console screen (Windows).
 */
void clear() {
    system("cls");
}

#else
 /**
  * @brief Moves the console cursor to the specified position (Unix).
  *
  * @param x The column number (horizontal position).
  * @param y The row number (vertical position).
  * @return Always returns 0.
  */
#include <termios.h>
#include <unistd.h>
int gotoxy(int x, int y) {
    printf("\033[%d;%dH", y, x);
    return 0;
}
/**
 * @brief Reads a single character from the console without echoing it (Unix).
 *
 * @return The character read from the console.
 */
int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
/**
 * @brief Clears the console screen (Unix).
 */
void clear() {
    system("clear");
}
#endif

void drawBox(int x, int y, int width, int height) {
    for (int i = 0; i < height; i++) {
        gotoxy(x, y + i);
        if (i == 0 || i == height - 1) {
            for (int j = 0; j < width; j++) {
                printf("-");
            }
        }
        else {
            printf("|");
            for (int j = 1; j < width - 1; j++) {
                printf(" ");
            }
            printf("|");
        }
    }
}

/**
 * @brief Displays the user authentication menu and navigates based on user input.
 *
 * Options include login, registration, admin access, and exit.
 * @param choice The currently selected menu option.
 */
void userAuthMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);

    gotoxy(48, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- User Menu -*-");

    for (int i = 1; i <= 4; i++) {
        gotoxy(50, 6 + i * 2);
        if (choice == i) {
#ifdef _WIN32
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            printf("> ");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
#else
            printf("> ");
#endif
        }
        else {
            printf("  ");
        }
        switch (i) {
        case 1: printf("Login"); break;
        case 2: printf("Register"); break;
        case 3: printf("Admin"); break;
        case 4: printf("Exit"); break;
        }
        printf("\n");
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the main menu and navigates based on user input.
 *
 * Options include search, playlists, popular songs, recommended songs, and exit.
 * @param choice The currently selected menu option.
 */
void displayMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(48, 5);

#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Main Menu -*-\n");
    for (int i = 1; i <= 5; i++) {
        gotoxy(50, 6 + i * 2);
        if (choice == i) {
#ifdef _WIN32
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            printf("> ");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
#else
            printf("> ");
#endif
        }
        else {
            printf("  ");
        }
        switch (i) {
        case 1: printf("Search\n"); break;
        case 2: printf("Playlists\n"); break;
        case 3: printf("Popular Songs\n"); break;
        case 4: printf("Recommended Songs\n"); break;
        case 5: printf("Exit\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the search menu and navigates based on user input.
 *
 * Options include searching for songs, artists, albums, genres, and returning to the main menu.
 * @param choice The currently selected menu option.
 */
void searchMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(48, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Search Menu -*-\n");
    for (int i = 1; i <= 5; i++) {
        gotoxy(50, 6 + i * 2);
        if (choice == i) {
#ifdef _WIN32
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            printf("> ");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
#else
            printf("> ");
#endif
        }
        else {
            printf("  ");
        }
        switch (i) {
        case 1: printf("Search Songs\n"); break;
        case 2: printf("Search by Artist\n"); break;
        case 3: printf("Search Album\n"); break;
        case 4: printf("Search by Genre\n"); break;
        case 5: printf("Back to main Menu\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the playlist menu and navigates based on user input.
 *
 * Options include creating, editing, deleting, listing playlists, and returning to the main menu.
 * @param choice The currently selected menu option.
 */
void playlistMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(48, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Playlist Menu -*-\n");
    for (int i = 1; i <= 5; i++) {
        gotoxy(50, 6 + i * 2);
        if (choice == i) {
#ifdef _WIN32
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            printf("> ");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
#else
            printf("> ");
#endif
        }
        else {
            printf("  ");
        }
        switch (i) {
        case 1: printf("Create Playlist\n"); break;
        case 2: printf("Edit Playlist\n"); break;
        case 3: printf("Delete Playlist\n"); break;
        case 4: printf("List Playlist\n"); break;
        case 5: printf("Back to Main Menu\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the playlist editing menu and navigates based on user input.
 *
 * Options include adding songs, deleting songs, and returning to the main menu.
 * @param choice The currently selected menu option.
 */
void editPlaylistMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(48, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Playlist Editing Menu -*-\n");
    for (int i = 1; i <= 3; i++) {
        gotoxy(50, 6 + i * 2);
        if (choice == i) {
#ifdef _WIN32
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            printf("> ");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
#else
            printf("> ");
#endif
        }
        else {
            printf("  ");
        }
        switch (i) {
        case 1: printf("Add Songs to Playlist\n"); break;
        case 2: printf("Delete Songs from Playlist\n"); break;
        case 3: printf("back To Main Menu\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Handles the main menu logic.
 *
 * Allows the user to navigate the main menu and execute the selected option.
 * @return 0 when exiting the main menu.
 */
int mainMenu() {
    int choice = 1;
    while (1) {
        displayMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 5) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1:
                search();
                break;
            case 2:
                playlist();
                break;
            case 3:
                popularSongs();
                break;
            case 4:
                recommendedSongs();
                break;
            case 5:
                return 0;
            }
        }
    }
}

/**
 * @brief Handles the user authentication logic.
 *
 * Allows the user to navigate the authentication menu and execute the selected option.
 * @return 0 when exiting the authentication menu.
 */
int userAuth() {
    int choice = 1;
    while (1) {
        userAuthMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 4) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1: userLogin(); break;
            case 2: userRegister(); break;
            case 3: adminAuth(); break;
            case 4: return 0;
            }
        }
    }
}

/**
 * @brief Handles the search menu logic.
 *
 * Allows the user to navigate the search menu and execute the selected search option.
 * @return 0 when exiting the search menu.
 */
int search() {
    int choice = 1;
    while (1) {
        searchMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 5) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1: searchMusic(); break;
            case 2: searchArtist(); break;
            case 3: searchAlbum(); break;
            case 4: searchGenre(); break;
            case 5: return 0;
            }
        }
    }
}

/**
 * @brief Handles the playlist menu logic.
 *
 * Allows the user to navigate the playlist menu and execute the selected playlist-related option.
 * @return 0 when exiting the playlist menu.
 */
int playlist() {
    int choice = 1;
    while (1) {
        playlistMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 5) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1:
                createPlaylist();
                break;
            case 2:
                editPlaylistMenuOption();
                break;
            case 3:
                deletePlaylistOption();
                break;
            case 4:
                listPlaylists();
                break;
            case 5:
                return 0;
            }
        }
    }
}

/**
 * @brief Handles the playlist editing menu logic.
 *
 * Allows the user to navigate the playlist editing menu and execute the selected option.
 * @return 0 when exiting the playlist editing menu.
 */
int editPlaylist() {
    int choice = 1;
    while (1) {
        editPlaylistMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 3) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1:
                // add songs to playlist
                break;
            case 2:
                // delete songs from playlist
                break;
            case 3:
                return 0;
            }
        }
    }
}

/**
 * @brief Entry point of the application.
 *
 * Starts with the user authentication menu.
 *
 * @return 0 on successful execution.
 */
int main() {
    userAuth();
    return 0;
}
