/**
 * @file musicapp.h
 * @brief Music Application header file
 *
 */

#ifndef MUSIC_APP_H
#define MUSIC_APP_H

#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif


int admin();
void adminMenu(int choice);

void drawBox(int x, int y, int width, int height);
int gotoxy(int x, int y);
void clear();

void userAuthMenu(int choice);
void displayMenu(int choice);
int mainMenu();
int userAuth();
void songsMenu(int choice);
int songs();
void artistMenu(int choice);
int artist();
void albumMenu(int choice);
int album();
void searchMenu(int choice);
int search();
void playlistMenu(int choice);
int playlist();
void genreMenu(int choice);
int genre();
void editPlaylistMenu(int choice);
int editPlaylist();


void addArtist();
void editArtist();
void deleteArtist();

void addGenre();
void editGenre();
void deleteGenre();

void addSongs();
void editSongs();
void deleteSongs();

void userRegister();
void userLogin();
void adminAuth();

void searchMusic();
void searchArtist();
void searchGenre();
void searchAlbum();

void createPlaylist();
void editPlaylistMenuOption();
void deletePlaylistOption();

void listPlaylists();

void popularSongs();
void recommendedSongs();


#endif // MUSIC_APP_H
