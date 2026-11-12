#include "ui.h"
#include <ncurses.h>
#include <format>

static void draw_bar(int y, int x, int width, double percent) {
    if (percent < 0.0) percent = 0.0;
    if (percent > 100.0) percent = 100.0;

    int color_pair = 1; 
    if (percent > 80.0) color_pair = 3;      
    else if (percent > 50.0) color_pair = 2; 

    int filled = static_cast<int>((percent / 100.0) * width);

    mvaddch(y, x, '[');
    attron(COLOR_PAIR(color_pair));
    for (int i = 0; i < width; ++i) {
        addch(i < filled ? '|' : ' ');
    }
    attroff(COLOR_PAIR(color_pair));
    printw("] %5.1f%%", percent);
}

void init_ui() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);           
    keypad(stdscr, TRUE);
    timeout(1000);       

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_GREEN, -1);
        init_pair(2, COLOR_YELLOW, -1);
        init_pair(3, COLOR_RED, -1);
        init_pair(4, COLOR_CYAN, -1);
    }
}

void draw_ui(const std::vector<SensorDevice>& sensors, const std::vector<CpuUsageItem>& cpu_usages, const RAM_DATA& ram) {
    erase();
    int row = 0;

    attron(A_BOLD | COLOR_PAIR(4));
    mvprintw(row++, 0, "=== VITALS-CLI SYSTEM MONITOR === (Press 'q' to quit)");
    attroff(A_BOLD | COLOR_PAIR(4));
    row++;

    attron(A_BOLD | COLOR_PAIR(4));
    mvprintw(row++, 0, "[ PROCESSOR (CPU) ]");
    attroff(A_BOLD | COLOR_PAIR(4));

    if (cpu_usages.empty()) {
        mvprintw(row++, 2, "Zbieranie probek...");
    } else {
        for (const auto& cpu : cpu_usages) {
            mvprintw(row, 2, "%-6s ", cpu.name.c_str());
            draw_bar(row, 9, 30, cpu.usage_percent);
            row++;
        }
    }
    row++;

    attron(A_BOLD | COLOR_PAIR(4));
    mvprintw(row++, 0, "[ RAM MEMORY ]");
    attroff(A_BOLD | COLOR_PAIR(4));

    mvprintw(row, 2, "RAM    ");
    draw_bar(row, 9, 30, ram.getUsagePercent());
    printw("  (%.2f GB / %.2f GB)", ram.getUsedGB(), ram.getTotalGB());
    row += 2;

    attron(A_BOLD | COLOR_PAIR(4));
    mvprintw(row++, 0, "[ (HWMON) ]");
    attroff(A_BOLD | COLOR_PAIR(4));

    for (const auto& dev : sensors) {
        attron(A_BOLD);
        mvprintw(row++, 2, "%s:", dev.name.c_str());
        attroff(A_BOLD);
        for (const auto& reading : dev.readings) {
            mvprintw(row++, 4, "- %s", reading.c_str());
        }
    }

    refresh();
}