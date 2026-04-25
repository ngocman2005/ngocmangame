#include "structures.h"

int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { -1, 0, 1, 0 };
random_device rd;
mt19937 rng(rd());

Maze::Maze(int W, int H) {
    w = W; h = H;
    g.resize(h, vector<Cell>(w));
}

bool Maze::in(int x, int y) {
    return x >= 0 && y >= 0 && x < w && y < h;
}

void Maze::removeWall(int x, int y, int nx, int ny, int d) {
    g[y][x].walls[d] = false;
    g[ny][nx].walls[(d + 2) % 4] = false;
}

void Maze::gen(int x, int y) {
    g[y][x].visited = true;
    vector<int> d = { 0, 1, 2, 3 };
    shuffle(d.begin(), d.end(), rng);
    for (int i : d) {
        int nx = x + dx[i], ny = y + dy[i];
        if (in(nx, ny) && !g[ny][nx].visited) {
            removeWall(x, y, nx, ny, i);
            gen(nx, ny);
        }
    }
}

void Maze::addTraps(int c) {
    uniform_int_distribution<int> rx(0, w - 1);
    uniform_int_distribution<int> ry(0, h - 1);
    for (int i = 0; i < c; i++) {
        int x = rx(rng), y = ry(rng);
        if ((x != 0 || y != 0) && (x != w - 1 || y != h - 1))
            g[y][x].trap = true;
    }
}

void Maze::print(pair<int, int> p, pair<int, int> e) {
    int view = 2;
    for (int i = 0; i < w; i++) cout << "+---";
    cout << "+\n";
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            cout << (g[y][x].walls[3] ? "|" : " ");
            bool visible = abs(p.first - x) <= view && abs(p.second - y) <= view;
            if (!visible) cout << GRAY << " ? " << RESET;
            else if (p.first == x && p.second == y) cout << CYAN << " P " << RESET;
            else if (e.first == x && e.second == y) cout << RED << " M " << RESET;
            else if (x == w - 1 && y == h - 1) cout << GREEN << " E " << RESET;
            else if (g[y][x].trap) cout << YELLOW << " X " << RESET;
            else cout << "   ";
        }
        cout << "|\n";
        for (int x = 0; x < w; x++) {
            cout << "+";
            cout << (g[y][x].walls[2] ? "---" : "   ");
        }
        cout << "+\n";
    }
}

vector<pair<int, int>> Maze::bfs(pair<int, int> s, pair<int, int> t) {
    queue<pair<int, int>> q;
    map<pair<int, int>, pair<int, int>> par;
    vector<vector<int>> vis(h, vector<int>(w, 0));
    q.push(s);
    vis[s.second][s.first] = 1;
    while (!q.empty()) {
        auto c = q.front(); q.pop();
        if (c == t) break;
        for (int d = 0; d < 4; d++) {
            if (!g[c.second][c.first].walls[d]) {
                int nx = c.first + dx[d], ny = c.second + dy[d];
                if (in(nx, ny) && !vis[ny][nx]) {
                    vis[ny][nx] = 1;
                    par[{nx, ny}] = c;
                    q.push({ nx, ny });
                }
            }
        }
    }
    vector<pair<int, int>> path;
    if (par.find(t) == par.end() && s != t) return {};
    pair<int, int> cur = t;
    while (cur != s) {
        path.push_back(cur);
        cur = par[cur];
    }
    path.push_back(s);
    reverse(path.begin(), path.end());
    return path;
}

void cls() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void wait() {
#ifdef _WIN32
    Sleep(120);
#else
    usleep(120000);
#endif
}

void help() {
    cout << CYAN << "===== HOW TO PLAY =====\n" << RESET;
    cout << "W/A/S/D : Move\n" << RED << "M" << RESET << " : Monster\n" << GREEN << "E" << RESET << " : Exit\n" << YELLOW << "X" << RESET << " : Trap\n";
    cin.ignore(); cin.get();
}

pair<int, int> enemyMove(Maze& m, pair<int, int> e, pair<int, int> p) {
    auto path = m.bfs(e, p);
    if (path.size() > 1) return path[1];
    return e;
}

void play(int size) {
    Maze m(size, size); m.gen(0, 0); m.addTraps(size / 2);
    pair<int, int> player = { 0, 0 }, enemy = { size - 1, size - 1 };
    while (true) {
        cls(); m.print(player, enemy);
        if (player == enemy) { cout << RED << "YOU DIED!\n" << RESET; break; }
        if (player.first == size - 1 && player.second == size - 1) { cout << GREEN << "YOU WIN!\n" << RESET; break; }
        cout << "Move (WASD): ";
        char c; cin >> c; c = tolower(c);
        int x = player.first, y = player.second;
        if (c == 'w' && !m.g[y][x].walls[0]) y--;
        if (c == 'd' && !m.g[y][x].walls[1]) x++;
        if (c == 's' && !m.g[y][x].walls[2]) y++;
        if (c == 'a' && !m.g[y][x].walls[3]) x--;
        if (m.in(x, y)) {
            player = { x, y };
            if (m.g[y][x].trap) { cout << YELLOW << "TRAP!\n" << RESET; player = { 0, 0 }; wait(); }
        }
        enemy = enemyMove(m, enemy, player);
        wait();
    }
    cout << "Press ENTER...\n";
    cin.ignore(); cin.get();
}