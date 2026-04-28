#include <curses.h>
#include <stdlib.h>
#include <string.h>

#define MIN_WIDTH 80
#define MIN_HEIGHT 20

typedef enum { AENEAS = 1, SCIENTIST, TACTICUS, AI } Character;
typedef struct {
  char text[MIN_WIDTH];
  Character character;
  int is_lineend;
} Gameline;

typedef struct {
  Gameline *lines;
  int length;
} Scene;

Scene *initScene(Gameline *lines, int length) {
  Scene *s = malloc(sizeof(Scene));

  s->lines = malloc(length * sizeof(Gameline));
  for (int i = 0; i < length; ++i) {
    s->lines[i] = lines[i]; // just copying pointers, not data
  }

  s->length = length;
  return s;
}

Gameline scientist_0[] = {
    {"It's you! But how did you find me?", SCIENTIST, 1},
};

Gameline scientist_1[] = {
    {"It doesn't matter, thank god you are here!", SCIENTIST, 1},
    {"I need your help...", SCIENTIST, 1},
};

Gameline scientist_2[] = {
    {"I made a mistake...", SCIENTIST, 1},
};

Gameline scientist_3[] = {
    {"I am trying to bring back the minds of heros of myth,", SCIENTIST, 1},
    {"I want to show the world that you are all real. You understand!",
     SCIENTIST, 1},
    {"After you I thought I had done it,", SCIENTIST, 1},
    {"but apparently there are still kinks to work out.", SCIENTIST, 1},
    {"So I built this ", SCIENTIST, 0},
    {"AI ", AI, 0},
    {"to help me.", SCIENTIST, 1},
};

Gameline scientist_4[] = {
    {"The damn thing has a mind of its own!", SCIENTIST, 1},
    {"I sent it to reclaim the ghost of ", SCIENTIST, 0},
    {"Aeneas", AENEAS, 0},
    {", your cousin.", SCIENTIST, 1},
    {"But the damned thing hallucinated and combined ", SCIENTIST, 1},
    {"Itself", AI, 1},
    {"Aeneas", AENEAS, 1},
    {"and ", SCIENTIST, 0},
    {"Aeneas Tacticus", TACTICUS, 0},
    {", some old dead general... ", SCIENTIST, 1},
};

Gameline ai_0[] = {
    {"Not just any old dead general!", AI, 1},
    {"https://en.wikipedia.org/wiki/Invisible_ink", AI, 1},
    {"and our namesake!", AI, 1},

};

Gameline scientist_5[] = {
    {"See! The damned thing is completely off its rocker!", SCIENTIST, 1},
    {"It says it needs to find the names of 3 poets, whatever that means,",
     SCIENTIST, 1},
    {"and then it just starts talking nonsense.", SCIENTIST, 1},
    {"Maybe if you listen to it you can figure out what it wants?", SCIENTIST,
     1},
};

Gameline ai_1[] = {
    {"Yes! Listen! Listen!", AI, 1},
};

Gameline aeneas_0[] = {
    {"Cousin, oh to see you like this,", AENEAS, 1},
    {"alive.", AENEAS, 1},
    {"", AENEAS, 1},
    {"I have been thinking of you while standing on this shore,", AENEAS, 1},
    {"watching our city burn. ", AENEAS, 1},
    {"", AENEAS, 1},
    {"I should have listened to you.", AENEAS, 1},
    {"I should have believed.", AENEAS, 1}};

Gameline tacticus_0[] = {
    {"When a city is in fear precautions must also be taken as follows.",
     TACTICUS, 1},
    {"Close the other gates but leave one open", TACTICUS, 1},
    {"where access to the city is most difficult,", TACTICUS, 1},
    {"and where those who approach are going to be in plain sight", TACTICUS,
     1},
    {"for the longest distance.", TACTICUS, 1},
    {"...", TACTICUS, 1},
    {"But it is unsafe to open the entire gate", TACTICUS, 1},
    {"for beasts of burden, wagons, and loads.", TACTICUS, 1},
    {"...", TACTICUS, 1},
    {"the gates must not be opened incautiously early in the day", TACTICUS, 1},
    {"", TACTICUS, 1},
    {"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Aeneas_Tacticus/"
     "E*.html#28.1",
     AI, 1},
};

Gameline aeneas_1[] = {
    {"She was the grandmother of an age you never got to see", AENEAS, 1},
    {"She suffered and her daughters suffered the same", AENEAS, 1},
    {"and you too, dear cousin. I am so sorry.", AENEAS, 1},
    {"", AENEAS, 1},
    {"Taken by gods and men,", AENEAS, 1},
    {"their demand for freedom", AENEAS, 1},
    {"and revenge", AENEAS, 1},
    {"burned our world.", AENEAS, 1},
    {"", AENEAS, 1},
    {"You tried to save us.", AENEAS, 1},
};

Gameline ai_2[] = {
    {"Look!", AI, 1},
    {"/swan", AI, 1},
};

Gameline aeneas_2[] = {
    {"I can see, looking out from this shore", AENEAS, 1},
    {"across the sea to where they stole you way", AENEAS, 1},
    {"Clytemnestra standing above you", AENEAS, 1},
    {"Agememnon's blood on her axe", AENEAS, 1},
    {"and yours", AENEAS, 1},
    {"", AENEAS, 1},
    {"though of course you knew that was coming", AENEAS, 1},
    {"when they took you", AENEAS, 1},
};

Gameline tacticus_1[] = {
    {"I see you recieved my envelope! Open it now.", TACTICUS, 1},
    {"The most secret method of communication", TACTICUS, 1},
    {"that doubled stitch is your key", TACTICUS, 1},
};

Gameline ai_3[] = {
    {"Look! (if you want to know what ", AI, 0},
    {"Tacticus ", TACTICUS, 0},
    {"wrote about the cipher)", AI, 1},
    {"E*.html#31.16mid", AI, 1},
};

Gameline ai_4[] = {
    {"Look!", AI, 1},
    {"https://troy-burning-b58ad9aa8fde.herokuapp.com/<cipher solution>", AI,
     1},
};

Gameline aeneas_3[] = {
    {"Hellen, mad", AENEAS, 1},
    {"or understanding", AENEAS, 1},
    {"", AENEAS, 1},
    {"she could bring reighteous violence", AENEAS, 1},
    {"her beauty a curse and a weapon", AENEAS, 1},
};

Gameline aeneas_4[] = {
    {"And you, jealous", AENEAS, 1},
    {"you snatched at her golden veil", AENEAS, 1},
    {"or hoped desperately to prevent the death to come", AENEAS, 1},
    {"", AENEAS, 1},
    {"maybe you knew her pain", AENEAS, 1},
    {"", AENEAS, 1},
    {"because it was the pain from Apollo", AENEAS, 1},
    {"and soon Ajax", AENEAS, 1},
    {"and finally Agaememnon ", AENEAS, 1},
    {"", AENEAS, 1},
    {"as it had been her mother's pain", AENEAS, 1},
};

Gameline tacticus_2[] = {
    {"Attack the enemy where you are not unwilling to do battle,", TACTICUS, 1},
    {"and where you will not be at a disadvantage in the fight.", TACTICUS, 1},
    {"...", TACTICUS, 1},
    {"it is sometimes to your interest to give the enemy rein", TACTICUS, 1},
    {"and to allow him to lay waste as much of the land as he wishes,",
     TACTICUS, 1},
    {"where, while plundering and laden with spoil", TACTICUS, 1},
    {"he will easily suffer punishment at your hands.", TACTICUS, 1},
};

Gameline ai_5[] = {
    {"Look!", AI, 1},
    {"https://troy-burning-b58ad9aa8fde.herokuapp.com/hellen", AI, 1},
};

Gameline ai_6[] = {
    {"find the last names of the poets and find me", AI, 1},
    {"https://troy-burning-b58ad9aa8fde.herokuapp.com/poet-poet-poet", AI, 1},
    {"", AI, 1},
    {"This is the final screen.", AI, 1},
};
void print_centered(int y, int x, Gameline lines[], int length);

int main(void) {
  initscr();
  curs_set(0);
  start_color();
  noecho();
  keypad(stdscr, true);

  Scene *story[] = {
      initScene(scientist_0, 1),  initScene(scientist_1, 1),
      initScene(scientist_2, 1),  initScene(scientist_3, 7),
      initScene(scientist_4, 10), initScene(ai_0, 3),
      initScene(scientist_5, 4),  initScene(ai_1, 1),
      initScene(aeneas_0, 8),     initScene(tacticus_0, 12),
      initScene(aeneas_1, 10),    initScene(ai_2, 2),
      initScene(aeneas_2, 8),     initScene(tacticus_1, 3),
      initScene(ai_3, 4),         initScene(ai_4, 2),
      initScene(aeneas_3, 5),     initScene(aeneas_4, 11),
      initScene(tacticus_2, 7),   initScene(ai_5, 2),
      initScene(ai_6, 4),

  };

  int blue_color = init_pair(1, COLOR_BLUE, COLOR_BLACK);
  int yellow_color = init_pair(2, COLOR_YELLOW, COLOR_BLACK);
  int red_color = init_pair(3, COLOR_RED, COLOR_BLACK);
  int green_color = init_pair(4, COLOR_GREEN, COLOR_BLACK);
  int white_color = init_pair(5, COLOR_GREEN, COLOR_BLACK);

  int half_lines = LINES / 2;
  int half_cols = COLS / 2;

  int length = sizeof story / sizeof(Scene *);

  int pos = 0;
  int ch;
  while (pos < length) {
    if (LINES < MIN_HEIGHT || COLS < MIN_WIDTH) {
      printw("Please size up your window to continue\n");
      printw("Press [q] to quit");

      while (1) {
        ch = getch();

        if (ch == 'q') {
          endwin();
          return 0;
        }
      }
    }

    mvprintw(LINES - 4, 0, "Press [RIGHT ARROW] to go forward");
    mvprintw(LINES - 3, 0, "Press [LEFT ARROW] to go back");
    mvprintw(LINES - 2, 0, "Press [q] to quit");

    print_centered(half_lines, half_cols, story[pos]->lines,
                   story[pos]->length);
    refresh();

    while (1) {
      ch = getch();

      if (ch == KEY_LEFT) {
        if (pos == 0)
          break;
        pos--;
        break;
      }

      if (ch == KEY_RIGHT) {
        if (pos == length - 1)
          break;
        pos++;
        break;
      }

      if (ch == 'q') {
        endwin();
        return 0;
      }
    }

    clear();
    refresh();
  }

  endwin();
  return 0;
}

void print_centered(int row, int col, Gameline lines[], int length) {
  int i, j, accum_len = 0, col_width = 0;
  int adjust_row = length / 2 * -1;

  Gameline *accum = malloc(sizeof lines[0] * length);

  for (i = 0; i < length; i++) {

    accum[accum_len++] = lines[i];
    col_width += strlen(lines[i].text);

    if (lines[i].is_lineend == 1 || i + 1 == length) {
      int adjust_col = col_width / 2;

      for (j = 0; j < accum_len; j++) {
        attron(COLOR_PAIR(accum[j].character));
        mvprintw(row + adjust_row, col - adjust_col, "%s", accum[j].text);
        attroff(COLOR_PAIR(accum[j].character));

        adjust_col -= strlen(accum[j].text);
      }

      adjust_row++;
      accum_len = 0;
      col_width = 0;
    }
  }

  free(accum);
}
