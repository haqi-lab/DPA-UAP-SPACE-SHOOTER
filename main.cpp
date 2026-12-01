#include <ncurses.h>
#include <algorithm>
#include <ncurses.h>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <vector>
using namespace std;

struct Pos { int x, y; };

int main() {
    srand(time(nullptr));

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(0);  
    start_color();
    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);

    int H, W;
    getmaxyx(stdscr, H, W);
    if (H < 12 || W < 30) {
        endwin();
        puts("Terminal terlalu kecil (minimal 30x12).");
        return 1;
    }

    bool quit = false;
    while (!quit) {
        vector<Pos> peluru, musuh;
        int px = W / 2, score = 0, nyawa = 3, frame = 0;

        auto checkHits = [&]() {
            for (size_t b = 0; b < peluru.size();) {
                bool hit = false;
                for (size_t e = 0; e < musuh.size(); e++) {
                    if (peluru[b].x == musuh[e].x && peluru[b].y == musuh[e].y) {
                        musuh.erase(musuh.begin() + e);
                        score += 10;
                        hit = true;
                        break;
                    }
                }
                if (hit) peluru.erase(peluru.begin() + b);
                else b++;
            }
        };

        while (nyawa > 0 && !quit) {
          
            int ch;
            while ((ch = getch()) != ERR) {
                if (ch == KEY_LEFT || ch == 'a') px -= 2;
                if (ch == KEY_RIGHT || ch == 'd') px += 2;
                if (ch == 'q') quit = true;
            }
            px = max(1, min(W - 2, px));

            if (frame % 8 == 0) peluru.push_back({px, H - 2}); 

            for (auto& b : peluru) b.y--;
            for (size_t i = 0; i < peluru.size();)
                if (peluru[i].y < 1) peluru.erase(peluru.begin() + i);
                else i++;
            checkHits();

            int interval = max(8, 20 - score / 50);  
            if (frame % interval == 0)
                for (auto& e : musuh) e.y++;
            if (frame % 60 == 0) musuh.push_back({rand() % (W - 2) + 1, 1});
            checkHits();

            for (size_t i = 0; i < musuh.size();)
                if (musuh[i].y >= H - 1) { musuh.erase(musuh.begin() + i); nyawa--; }
                else i++;
            frame++;

            erase();
            attron(COLOR_PAIR(3));
            mvprintw(0, 0, "Skor: %d  Nyawa: %d  (Q keluar)", score, nyawa);
            for (auto& b : peluru) mvaddch(b.y, b.x, '|');
            attroff(COLOR_PAIR(3));
            attron(COLOR_PAIR(2));
            for (auto& e : musuh) mvaddch(e.y, e.x, 'V');
            attroff(COLOR_PAIR(2));
            attron(COLOR_PAIR(1));
            mvprintw(H - 1, px - 1, "/A\\");
            attroff(COLOR_PAIR(1));
            refresh();
            napms(20);  
        }

        if (quit) break;

        timeout(-1);
        erase();
        mvprintw(H / 2 - 1, W / 2 - 5, "GAME OVER");
        mvprintw(H / 2, W / 2 - 8, "Skor akhir: %d", score);
        mvprintw(H / 2 + 1, W / 2 - 10, "R = main lagi, Q = keluar");
        refresh();
        int ch;
        do { ch = getch(); } while (ch != 'r' && ch != 'q' && ch != ERR);
        if (ch != 'r') quit = true;
        timeout(0);
    }

    endwin();
    return 0;
}
