#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <sys/ioctl.h>
#include <unistd.h>

using namespace std;

const vector<string> glyph(char ch) {
    switch (ch) {
        case 'B': return {"11110", "11011", "11011", "11110", "11011", "11011", "11110"};
        case 'L': return {"11000", "11000", "11000", "11000", "11000", "11000", "11111"};
        case 'Y': return {"1100011", "1100011", "0110110", "0011100", "0011100", "0011100", "0011100"};
        case 'A': return {"01110", "11011", "11011", "11111", "11011", "11011", "11011"};
        case 'D': return {"11110", "11011", "11011", "11011", "11011", "11011", "11110"};
        case 'I': return {"11111", "00100", "00100", "00100", "00100", "00100", "11111"};
        case 'N': return {"110011", "111011", "111011", "110111", "110111", "110111", "110011"};
        default: return {};
    }
}

vector<int> hsv(double hue) {
    double sector = fmod(hue, 1.0) * 6.0;
    if (sector < 0) sector += 6.0;
    double x = 1.0 - fabs(fmod(sector, 2.0) - 1.0);
    double r = 0, g = 0, b = 0;
    if (sector < 1) r=1, g=x;
    else if (sector < 2) r=x, g=1;
    else if (sector < 3) g=1, b=x;
    else if (sector < 4) g=x, b=1;
    else if (sector < 5) r=x, b=1;
    else r=1, b=x;
    return {int(r*255), int(g*255), int(b*255)};
}

int main() {
    const string word = "BLYADINA";
    cout << "\033[2J\033[?25l" << flush;
    auto start = chrono::steady_clock::now();
    while (true) {
        auto now = chrono::steady_clock::now();
        double t = chrono::duration<double>(now - start).count();
        int width = 80, height = 24;
        winsize terminal{};
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal) == 0 && terminal.ws_col && terminal.ws_row) {
            width = terminal.ws_col;
            height = terminal.ws_row;
        } else {
            if (const char* c = getenv("COLUMNS")) width = max(30, atoi(c));
            if (const char* r = getenv("LINES")) height = max(10, atoi(r));
        }
        cout << "\033[2J\033[H";
        vector<vector<string>> letters;
        int total = 0;
        for (char ch : word) {
            letters.push_back(glyph(ch));
            total += int(glyph(ch)[0].size()) * 2 + 2;
        }
        total -= 2; // no gap after the final letter
        int x0 = max(0, (width - total) / 2);
        int offset = 0;
        for (int i = 0; i < int(word.size()); ++i) {
            const auto& g = letters[i];
            int y0 = int((height - 10) * (1.0 - (sin(t * 3.2 - i * 0.62) + 1.0) / 2.0));
            auto color = hsv(t * 0.12 + i * 0.105);
            string block = "\033[38;2;" + to_string(color[0]) + ";" + to_string(color[1]) + ";" + to_string(color[2]) + "m\xe2\x96\x88";
            for (int y = 0; y < int(g.size()); ++y) for (int x = 0; x < int(g[y].size()); ++x) if (g[y][x] == '1')
                for (int dx = 0; dx < 2; ++dx) {
                    int px = x0 + offset + x * 2 + dx, py = y0 + y;
                    if (px >= 0 && px < width && py >= 0 && py < height)
                        cout << "\033[" << py + 1 << ';' << px + 1 << 'H' << block;
                }
            offset += int(g[0].size()) * 2 + 2;
        }
        cout << "\033[0m";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(33));
    }
}
