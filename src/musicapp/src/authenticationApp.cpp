/**
 * @file authenticationApp.cpp
 * @brief Application-level user and admin management functionalities.
 *
 * This file includes functions for user registration, login, and admin authentication.
 */

#include <stdio.h>
#include "../../musicapp/header/musicapp.h"
#include "../../music/header/music.h"

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#endif

 /**
  * @brief Registers a new user in the system.
  *
  * Prompts the user to input a username and password, then saves the information
  * to the user file using Huffman-compressed password storage.
  */
void userRegister() {
    clear();
    drawBox(20, 3, 80, 20);

    User user;
    gotoxy(50, 8);
    printf("Username: ");
    scanf("%49s", user.userName);

    gotoxy(50, 10);
    printf("Password: ");
    scanf("%19s", user.userPassword);

    if (saveUser(&user)) {
        gotoxy(50, 12);
        printf("User registered successfully.\n");
    }
    else {
        gotoxy(50, 12);
        printf("Error: Could not save user data.\n");
    }

    gotoxy(50, 14);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Authenticates a user login.
 *
 * Prompts the user to enter a username and password. The input is validated
 * against the stored user data using Huffman-compressed password matching.
 */
void userLogin() {
    clear();
    drawBox(20, 3, 80, 20);

    char username[50], password[20];
    gotoxy(50, 8);
    printf("Enter username: ");
    scanf("%49s", username);

    gotoxy(50, 10);
    printf("Enter password: ");
    scanf("%19s", password);

    if (checkUser(username, password) == 1) {
        gotoxy(50, 12);
        printf("Login successful!\n");
        gotoxy(50, 14);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        mainMenu();
    }
    else {
        gotoxy(50, 12);
        printf("Error: Incorrect username or password.\n");
        gotoxy(50, 14);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
    }
}

/**
 * @brief Authenticates admin credentials.
 *
 * Prompts the admin to enter a predefined AdminID and password. If the credentials
 * match, the admin is granted access to the admin menu.
 */
void adminAuth() {
    clear();
    drawBox(20, 3, 80, 20);

    char adminName[20], adminPassword[20];
    gotoxy(50, 8);
    printf("Enter AdminID: ");
    scanf("%19s", adminName);

    gotoxy(50, 10);
    printf("Enter password: ");
    scanf("%19s", adminPassword);

    if (strcmp(adminName, "admin") == 0 && strcmp(adminPassword, "1234") == 0) {
        gotoxy(50, 12);
        printf("Admin authenticated successfully.\n");
        gotoxy(50, 14);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        admin();
    }
    else {
        gotoxy(50, 12);
        printf("Error: Incorrect AdminID or password.\n");
        gotoxy(50, 14);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
    }
}
