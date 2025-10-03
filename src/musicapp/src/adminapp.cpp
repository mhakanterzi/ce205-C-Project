/**
 * @file adminapp.cpp
 * @brief Provides the implementation for admin menu navigation and related submenus.
 *
 * This file includes the logic for navigating through the admin menu
 * and its related submenus such as songs, artists, albums, and genres.
 */

 /**
  * @brief Includes the header for the music application functionalities.
  *
  * Provides access to the main menu and utility functions for managing
  * the music app's high-level operations.
  */
#include "../../musicapp/header/musicapp.h"

  /**
   * @brief Includes the header for the music management functionalities.
   *
   * Provides access to the data structures and functions for managing songs,
   * artists, albums, and genres.
   */
#include "../../music/header/music.h"

#ifdef _WIN32
   /**
    * @brief Includes Windows-specific libraries for console and system control.
    *
    * Provides functionality such as text attributes and key input handling
    * for the Windows platform.
    */
#include <conio.h>
#include <windows.h>
#endif


/**
 * @brief Displays the admin menu and navigates based on user input.
 *
 * Provides navigation options for managing songs, artists, genres, albums,
 * and exiting the menu.
 *
 * @param choice The currently selected menu option.
 */
void adminMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(38, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Admin Menu -*-\n");
    for (int i = 1; i <= 5; i++) {
        gotoxy(40, 6 + i * 2);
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
        case 1: printf("Songs\n"); break;
        case 2: printf("Artist\n"); break;
        case 3: printf("Genre\n"); break;
        case 4: printf("Album\n"); break;
        case 5: printf("Exit\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the songs menu and navigates based on user input.
 *
 * Provides options for adding, editing, deleting songs, and returning
 * to the admin menu.
 *
 * @param choice The currently selected menu option.
 */
void songsMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(38, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Songs Menu -*-\n");
    for (int i = 1; i <= 4; i++) {
        gotoxy(40, 6 + i * 2);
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
        case 1: printf("Add Songs\n"); break;
        case 2: printf("Edit Songs\n"); break;
        case 3: printf("Delete Songs\n"); break;
        case 4: printf("Back to Admin Menu\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the artist menu and navigates based on user input.
 *
 * Provides options for adding, editing, deleting artists, and returning
 * to the admin menu.
 *
 * @param choice The currently selected menu option.
 */
void artistMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(38, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Artist Menu -*-\n");
    for (int i = 1; i <= 4; i++) {
        gotoxy(40, 6 + i * 2);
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
        case 1: printf("Add Artist\n"); break;
        case 2: printf("Edit Artist\n"); break;
        case 3: printf("Delete Artist\n"); break;
        case 4: printf("Back to Admin Menu\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the album menu and navigates based on user input.
 *
 * Provides options for adding, updating, deleting albums, and returning
 * to the admin menu.
 *
 * @param choice The currently selected menu option.
 */
void albumMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(38, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Album Menu -*-\n");
    for (int i = 1; i <= 4; i++) {
        gotoxy(40, 6 + i * 2);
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
        case 1: printf("Add Album\n"); break;
        case 2: printf("Edit Album\n"); break;
        case 3: printf("Delete Album\n"); break;
        case 4: printf("Back to Admin Menu\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Displays the genre menu and navigates based on user input.
 *
 * Provides options for adding, editing, deleting genres, and returning
 * to the admin menu.
 *
 * @param choice The currently selected menu option.
 */
void genreMenu(int choice) {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(38, 5);
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 1);
#endif
    printf("-*- Genre Menu -*-\n");
    for (int i = 1; i <= 4; i++) {
        gotoxy(40, 6 + i * 2);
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
        case 1: printf("Add Genre\n"); break;
        case 2: printf("Edit Genre\n"); break;
        case 3: printf("Delete Genre\n"); break;
        case 4: printf("Back to Admin Menu\n"); break;
        }
    }
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#endif
}

/**
 * @brief Handles the main admin menu logic.
 *
 * Continuously displays the admin menu and responds to user input for
 * navigating and selecting menu options.
 *
 * @return 0 when exiting the admin menu.
 */
int admin() {
    int choice = 1;
    while (1) {
        adminMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) { // up arrow
            choice--;
        }
        else if (ch == 80 && choice < 5) { // down arrow
            choice++;
        }
        else if (ch == 13) { // Enter
            switch (choice) {
            case 1: songs(); break;
            case 2: artist(); break;
            case 3: genre(); break;
            case 4: album(); break;
            case 5: return 0;
            }
        }
    }
}

/**
 * @brief Handles the songs menu logic.
 *
 * Continuously displays the songs menu and responds to user input for
 * navigating and selecting menu options.
 *
 * @return 0 when exiting the songs menu.
 */
int songs() {
    int choice = 1;
    while (1) {
        songsMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 4) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1: addSongs(); break;
            case 2: editSongs(); break;
            case 3: deleteSongs(); break;
            case 4: return 0;
            }
        }
    }
}

/**
 * @brief Handles the artist menu logic.
 *
 * Continuously displays the artist menu and responds to user input for
 * navigating and selecting menu options.
 *
 * @return 0 when exiting the artist menu.
 */
int artist() {
    int choice = 1;
    while (1) {
        artistMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 4) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1: addArtist(); break;
            case 2: editArtist(); break;
            case 3: deleteArtist(); break;
            case 4: return 0;
            }
        }
    }
}

/**
 * @brief Handles the album menu logic.
 *
 * Continuously displays the album menu and responds to user input for
 * navigating and selecting menu options.
 *
 * @return 0 when exiting the album menu.
 */
int album() {
    int choice = 1;
    while (1) {
        albumMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 4) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1: addAlbum(); break;
            case 2: updateAlbum(); break;
            case 3: deleteAlbum(); break;
            case 4: return 0;
            }
        }
    }
}

/**
 * @brief Handles the genre menu logic.
 *
 * Continuously displays the genre menu and responds to user input for
 * navigating and selecting menu options.
 *
 * @return 0 when exiting the genre menu.
 */
int genre() {
    int choice = 1;
    while (1) {
        genreMenu(choice);
        char ch = getch();
        if (ch == 72 && choice > 1) {
            choice--;
        }
        else if (ch == 80 && choice < 4) {
            choice++;
        }
        else if (ch == 13) {
            switch (choice) {
            case 1: addGenre(); break;
            case 2: editGenre(); break;
            case 3: deleteGenre(); break;
            case 4: return 0;
            }
        }
    }
}
