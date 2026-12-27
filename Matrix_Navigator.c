#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <float.h>
#include <time.h>
#include <windows.h>

#define N_LOC 10
#define MAP_W 70
#define MAP_H 24
#define TOTAL_W 114
#define INF (DBL_MAX / 4.0)

enum {
    C_DEF = 7, C_DIM = 8, C_GREEN = 10, C_CYAN = 11,
    C_RED = 12, C_MAG = 13, C_YELLOW = 14, C_WHITE = 15
};

typedef struct { int x, y; } Coord;
typedef struct Edge {
    int to;
    double km, base_min, traffic;
    char road[24];
    struct Edge* next;
} Edge;
typedef struct { char name[20]; Edge* head; } Node;
typedef struct { int n; Node nodes[N_LOC]; } Graph;

HANDLE hCon;
Coord LOCS[N_LOC] = {
    {34, 10}, {17, 21}, {41, 17}, {14, 8}, {53, 3},
    {54, 9},  {46, 6},  {7, 3},   {29, 14}, {24, 19}
};

void xy(int x, int y) { COORD c = {(SHORT)x, (SHORT)y}; SetConsoleCursorPosition(hCon, c); }
void col(int c) { SetConsoleTextAttribute(hCon, (WORD)c); }
void cls() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hCon, &csbi)) return;
    DWORD cells = (DWORD)csbi.dwSize.X * csbi.dwSize.Y, n;
    COORD top = {0, 0};
    FillConsoleOutputCharacterA(hCon, ' ', cells, top, &n);
    FillConsoleOutputAttribute(hCon, C_DEF, cells, top, &n);
    SetConsoleCursorPosition(hCon, top);
}
void flushIn() { int c; while ((c = getchar()) != '\n' && c != EOF); }
int readInt() {
    int v;
    if (scanf("%d", &v) == 1) return v;
    if (feof(stdin)) exit(0);
    flushIn();
    return -99;
}
void showCursor(bool show) {
    CONSOLE_CURSOR_INFO ci = {20, show ? TRUE : FALSE};
    SetConsoleCursorInfo(hCon, &ci);
}

int trafficColor(double t) { return t < 1.3 ? C_GREEN : (t < 1.75 ? C_YELLOW : C_RED); }
const char* trafficTag(double t) { return t < 1.3 ? "CLR" : (t < 1.75 ? "MOD" : "JAM"); }

void drawBox(int x1, int y1, int x2, int y2, int c) {
    col(c);
    for (int x = x1 + 1; x < x2; x++) {
        xy(x, y1); putchar(205); xy(x, y2); putchar(205);
    }
    for (int y = y1 + 1; y < y2; y++) {
        xy(x1, y); putchar(186); xy(x2, y); putchar(186);
    }
    xy(x1, y1); putchar(201); xy(x2, y1); putchar(187);
    xy(x1, y2); putchar(200); xy(x2, y2); putchar(188);
}

void drawHeader(const char* title, const char* traffic_status) {
    time_t now = time(NULL);
    struct tm* lt = localtime(&now);
    struct tm t = lt ? *lt : (struct tm){0};
    drawBox(0, 0, TOTAL_W - 1, MAP_H + 2, C_DIM);
    for (int y = 1; y < MAP_H + 2; y++) { xy(MAP_W + 2, y); col(C_DIM); putchar(186); }
    xy(MAP_W + 2, 0); putchar(203); xy(MAP_W + 2, MAP_H + 2); putchar(202);
    xy(2, 1); col(C_YELLOW); printf("%-68s", title);
    xy(MAP_W + 4, 1); col(C_CYAN); printf("LIVE %02d:%02d | %-21s", t.tm_hour, t.tm_min, traffic_status);
    xy(1, 2); col(C_DIM);
    for (int x = 1; x < TOTAL_W - 1; x++) putchar(x == MAP_W + 2 ? 206 : 196);
    col(C_DEF);
}

void drawLine(int x1, int y1, int x2, int y2, int c, unsigned char sym, int delay_ms) {
    int dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;
    for (;;) {
        if (delay_ms > 0) {
            xy(x1 + 2, y1 + 3); col(C_WHITE); putchar('*'); Sleep(delay_ms);
        }
        xy(x1 + 2, y1 + 3); col(c); putchar(sym);
        if (x1 == x2 && y1 == y2) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

void clearRightPanel() {
    for (int y = 3; y <= MAP_H + 1; y++) {
        xy(MAP_W + 3, y);
        printf("%*s", TOTAL_W - MAP_W - 4, "");
    }
}

void drawNodes(Graph* g, int start, int end) {
    for (int i = 0; i < g->n; i++) {
        xy(LOCS[i].x + 2, LOCS[i].y + 3);
        if (i == start)      { col(C_GREEN);  putchar('S'); }
        else if (i == end)   { col(C_MAG);    putchar('D'); }
        else                 { col(C_WHITE);  putchar('O'); }
        xy(LOCS[i].x + 4, LOCS[i].y + 3);
        col(i == start ? C_GREEN : (i == end ? C_MAG : C_DEF));
        printf("%s", g->nodes[i].name);
    }
}

void drawMap(Graph* g, int start, int end) {
    for (int y = 3; y <= MAP_H; y++) { xy(1, y); printf("%*s", MAP_W + 1, ""); }
    for (int u = 0; u < g->n; u++) {
        for (Edge* e = g->nodes[u].head; e; e = e->next) {
            if (u < e->to)
                drawLine(LOCS[u].x, LOCS[u].y, LOCS[e->to].x, LOCS[e->to].y,
                         trafficColor(e->traffic), '.', 0);
        }
    }
    drawNodes(g, start, end);
    xy(2, MAP_H + 1);
    col(C_GREEN); printf("S:Start "); col(C_MAG); printf("D:Dest ");
    col(C_DIM); printf("| ");
    col(C_GREEN); printf("Clear "); col(C_YELLOW); printf("Mod "); col(C_RED); printf("Jam ");
    col(C_DIM); printf("| "); col(C_CYAN); printf("%c Fastest Route", 219);
    col(C_DEF);
}

void animateRoute(Graph* g, int path[], int len) {
    if (len < 2) return;
    for (int i = 0; i < len - 1; i++) {
        drawLine(LOCS[path[i]].x, LOCS[path[i]].y,
                 LOCS[path[i + 1]].x, LOCS[path[i + 1]].y, C_CYAN, 219, 18);
    }
    drawNodes(g, path[0], path[len - 1]);
}

void addRoad(Graph* g, int u, int v, double km, double min, const char* road) {
    if (!g || u < 0 || u >= g->n || v < 0 || v >= g->n) return;
    int pair[2][2] = {{u, v}, {v, u}};
    for (int k = 0; k < 2; k++) {
        Edge* e = (Edge*)malloc(sizeof(Edge));
        if (!e) exit(1);
        e->to = pair[k][1]; e->km = km; e->base_min = min; e->traffic = 1.0;
        strncpy(e->road, road, 23); e->road[23] = '\0';
        e->next = g->nodes[pair[k][0]].head;
        g->nodes[pair[k][0]].head = e;
    }
}

Edge* findEdge(Graph* g, int u, int v) {
    if (!g || u < 0 || u >= g->n) return NULL;
    for (Edge* e = g->nodes[u].head; e; e = e->next)
        if (e->to == v) return e;
    return NULL;
}

const char* applyTraffic(Graph* g, int mode) {
    time_t now = time(NULL);
    struct tm* lt = localtime(&now);
    int hr = lt ? lt->tm_hour : 12;
    int min = lt ? lt->tm_min : 0;
    double rush = 1.0;
    const char* status;
    if (mode == 1) { rush = 1.0; status = "Manual: Low"; }
    else if (mode == 2) { rush = 1.5; status = "Manual: Med"; }
    else if (mode == 3) { rush = 2.3; status = "Manual: High"; }
    else {
        if ((hr >= 8 && hr <= 11) || (hr >= 17 && hr <= 21)) { rush = 1.65; status = "Peak Rush Hour"; }
        else if (hr >= 12 && hr <= 16) { rush = 1.25; status = "Daytime Flow"; }
        else { rush = 1.0; status = "Free Flow"; }
    }

    unsigned int seed = (unsigned int)(hr * 60 + min / 2);
    for (int u = 0; u < g->n; u++) {
        for (Edge* e = g->nodes[u].head; e; e = e->next) {
            if (u < e->to) {
                double factor = rush;
                if (mode == 0) {
                    unsigned int h = (seed * 31u + (unsigned)(u * 17 + e->to * 13)) % 100u;
                    double jitter = (h < 25) ? 0.78 : (h < 70 ? 1.0 : 1.42);
                    factor = rush * jitter;
                    if (factor < 1.0) factor = 1.0;
                    if (factor > 2.6) factor = 2.6;
                }
                e->traffic = factor;
                Edge* rev = findEdge(g, e->to, u);
                if (rev) rev->traffic = factor;
            }
        }
    }
    return status;
}

Graph* buildDehradunMap() {
    Graph* g = (Graph*)calloc(1, sizeof(Graph));
    if (!g) exit(1);
    g->n = N_LOC;
    const char* names[N_LOC] = {
        "Clock Tower", "ISBT", "Railway Stn", "Ballupur Chk", "Max Hospital",
        "Pacific Mall", "Rajpur Road", "FRI", "Coronation H", "Doon Uni"
    };
    for (int i = 0; i < N_LOC; i++) {
        strncpy(g->nodes[i].name, names[i], sizeof(g->nodes[i].name) - 1);
        g->nodes[i].name[sizeof(g->nodes[i].name) - 1] = '\0';
    }

    addRoad(g, 0, 2, 1.8, 5.0,  "Saharanpur Rd");
    addRoad(g, 0, 6, 3.2, 8.0,  "Rajpur Rd");
    addRoad(g, 0, 8, 1.5, 4.0,  "EC Road");
    addRoad(g, 0, 3, 2.8, 7.0,  "Chakrata Rd");
    addRoad(g, 1, 3, 5.2, 11.0, "GMS / Bypass");
    addRoad(g, 1, 9, 3.4, 7.0,  "Haridwar Bypass");
    addRoad(g, 2, 1, 4.8, 10.0, "Saharanpur Rd");
    addRoad(g, 2, 8, 1.9, 5.0,  "Haridwar Rd");
    addRoad(g, 3, 7, 3.0, 7.0,  "Chakrata Rd");
    addRoad(g, 3, 6, 4.2, 9.5,  "Kaulagarh Rd");
    addRoad(g, 4, 6, 5.5, 12.0, "Mussoorie Div");
    addRoad(g, 5, 6, 2.0, 5.0,  "Jakhan Rd");
    addRoad(g, 8, 9, 4.6, 10.0, "Kedarpur Rd");
    return g;
}

void freeGraph(Graph* g) {
    for (int i = 0; i < g->n; i++) {
        Edge* e = g->nodes[i].head;
        while (e) { Edge* nxt = e->next; free(e); e = nxt; }
    }
    free(g);
}

void dijkstra(Graph* g, int start, int end, bool use_traffic, bool animate,
              double times[], int parent[]) {
    bool vis[N_LOC] = {false};
    for (int i = 0; i < g->n; i++) { times[i] = INF; parent[i] = -1; }
    times[start] = 0.0;

    int log_y = 14;
    if (animate) { xy(MAP_W + 4, log_y++); col(C_DIM); printf("Scanning live routes..."); }

    for (int c = 0; c < g->n; c++) {
        int u = -1; double best = INF;
        for (int i = 0; i < g->n; i++)
            if (!vis[i] && times[i] < best) { best = times[i]; u = i; }
        if (u == -1 || u == end) break;
        vis[u] = true;

        if (animate && u != start) {
            xy(LOCS[u].x + 2, LOCS[u].y + 3); col(C_YELLOW); putchar('*');
            if (log_y <= MAP_H) {
                xy(MAP_W + 4, log_y++); col(C_DIM); printf("> %-14s", g->nodes[u].name);
            }
            Sleep(75);
        }
        for (Edge* e = g->nodes[u].head; e; e = e->next) {
            double w = e->base_min * (use_traffic ? e->traffic : 1.0);
            if (!vis[e->to] && times[u] + w < times[e->to]) {
                times[e->to] = times[u] + w;
                parent[e->to] = u;
            }
        }
    }
}

int buildPath(int start, int end, int parent[], int path[]) {
    if (start < 0 || start >= N_LOC || end < 0 || end >= N_LOC) return 0;
    int rev[N_LOC], n = 0;
    for (int cur = end; cur != -1 && n < N_LOC; cur = parent[cur]) {
        rev[n++] = cur;
        if (cur == start) break;
    }
    if (n == 0 || rev[n - 1] != start) return 0;
    for (int i = 0; i < n; i++) path[i] = rev[n - 1 - i];
    return n;
}

void prims(Graph* g, double keys[], int parent[]) {
    bool mst[N_LOC] = {false};
    for (int i = 0; i < g->n; i++) { keys[i] = INF; parent[i] = -1; }
    keys[0] = 0.0;
    for (int c = 0; c < g->n; c++) {
        int u = -1; double best = INF;
        for (int i = 0; i < g->n; i++)
            if (!mst[i] && keys[i] < best) { best = keys[i]; u = i; }
        if (u == -1) break;
        mst[u] = true;
        for (Edge* e = g->nodes[u].head; e; e = e->next) {
            double w = e->base_min * e->traffic;
            if (!mst[e->to] && w < keys[e->to]) { keys[e->to] = w; parent[e->to] = u; }
        }
    }
}

void floydWarshall(Graph* g, int next[][N_LOC]) {
    double dist[N_LOC][N_LOC];
    for (int i = 0; i < g->n; i++)
        for (int j = 0; j < g->n; j++) {
            dist[i][j] = (i == j) ? 0.0 : INF;
            next[i][j] = (i == j) ? j : -1;
        }
    for (int u = 0; u < g->n; u++)
        for (Edge* e = g->nodes[u].head; e; e = e->next) {
            double w = e->base_min * e->traffic;
            if (w < dist[u][e->to]) { dist[u][e->to] = w; next[u][e->to] = e->to; }
        }
    for (int k = 0; k < g->n; k++)
        for (int i = 0; i < g->n; i++)
            for (int j = 0; j < g->n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
}

void showRouteSummary(Graph* g, int path[], int len, double saved_min) {
    clearRightPanel();
    if (len < 2) {
        xy(MAP_W + 4, 4); col(C_RED); printf("NO ROUTE FOUND!");
        return;
    }
    double live_min = 0, base_min = 0, total_km = 0;
    for (int i = 0; i < len - 1; i++) {
        Edge* e = findEdge(g, path[i], path[i + 1]);
        if (!e) continue;
        live_min += e->base_min * e->traffic;
        base_min += e->base_min;
        total_km += e->km;
    }
    time_t eta_t = time(NULL) + (time_t)llround(live_min * 60.0);
    struct tm* lt = localtime(&eta_t);
    struct tm eta = lt ? *lt : (struct tm){0};
    int delay = (int)llround(live_min - base_min);

    int y = 3;
    xy(MAP_W + 4, y++); col(C_CYAN);
    printf("FASTEST: %d min (%.1f km)", (int)llround(live_min), total_km);
    xy(MAP_W + 4, y++); col(C_WHITE);
    printf("ETA %02d:%02d", eta.tm_hour, eta.tm_min);
    col(delay > 2 ? C_YELLOW : C_GREEN);
    printf("  (+%d min traffic)", delay < 0 ? 0 : delay);
    if (saved_min >= 0.8) {
        xy(MAP_W + 4, y++); col(C_GREEN);
        printf("Rerouted: Saves ~%d min vs jam", (int)llround(saved_min));
    }
    y++;
    xy(MAP_W + 4, y++); col(C_DIM); printf("Turn-by-Turn Navigation:");
    for (int i = 0; i < len - 1 && y <= MAP_H; i++) {
        Edge* e = findEdge(g, path[i], path[i + 1]);
        if (!e) continue;
        xy(MAP_W + 4, y++);
        col(trafficColor(e->traffic)); printf("[%s] ", trafficTag(e->traffic));
        col(C_DEF); printf("%-14s ", e->road);
        col(C_WHITE); printf("%2dm", (int)llround(e->base_min * e->traffic));
    }
}

void printLocations(Graph* g, int start_y) {
    xy(MAP_W + 4, start_y); col(C_YELLOW); printf("Locations (Dehradun):");
    for (int i = 0; i < 5; i++) {
        xy(MAP_W + 4, start_y + 1 + i); col(C_DEF);
        printf("%d:%-13s %d:%-13s", i, g->nodes[i].name, i + 5, g->nodes[i + 5].name);
    }
}

int askTrafficMode(int y) {
    int m = -1;
    showCursor(true);
    while (m < 0 || m > 3) {
        xy(MAP_W + 4, y); col(C_CYAN); printf("Traffic (0:Live 1:L 2:M 3:H):     ");
        xy(MAP_W + 34, y);
        m = readInt();
    }
    showCursor(false);
    return m;
}

void runDijkstraSession(Graph* g) {
    cls();
    const char* status = applyTraffic(g, 0);
    drawHeader("MATRIX NAVIGATOR - LIVE ROUTE", status);
    drawMap(g, -1, -1);
    printLocations(g, 3);

    int s = -1, d = -1;
    showCursor(true);
    while (s < 0 || s >= N_LOC) {
        xy(MAP_W + 4, 10); col(C_CYAN); printf("Start ID (0-9):      ");
        xy(MAP_W + 20, 10); s = readInt();
    }
    while (d < 0 || d >= N_LOC || d == s) {
        xy(MAP_W + 4, 11); col(C_CYAN); printf("Dest ID  (0-9):      ");
        xy(MAP_W + 20, 11); d = readInt();
    }
    int mode = askTrafficMode(12);
    status = applyTraffic(g, mode);
    drawHeader("MATRIX NAVIGATOR - LIVE ROUTE", status);
    drawMap(g, s, d);

    double t_live[N_LOC], t_base[N_LOC];
    int p_live[N_LOC], p_base[N_LOC], path[N_LOC], alt_path[N_LOC];

    dijkstra(g, s, d, true, true, t_live, p_live);
    dijkstra(g, s, d, false, false, t_base, p_base);

    int len = buildPath(s, d, p_live, path);
    int alt_len = buildPath(s, d, p_base, alt_path);
    double alt_live_cost = 0;
    for (int i = 0; i < alt_len - 1; i++) {
        Edge* e = findEdge(g, alt_path[i], alt_path[i + 1]);
        if (e) alt_live_cost += e->base_min * e->traffic;
    }
    double saved = (alt_len > 1 && alt_live_cost > t_live[d]) ? (alt_live_cost - t_live[d]) : 0.0;

    drawMap(g, s, d);
    animateRoute(g, path, len);
    showRouteSummary(g, path, len, saved);

    xy(MAP_W + 4, MAP_H + 1); col(C_DIM); printf("Press Enter for menu...");
    flushIn(); getchar();
}

void runPrimsSession(Graph* g) {
    cls();
    const char* status = applyTraffic(g, 0);
    drawHeader("PRIM'S MST - EMERGENCY CORRIDOR", status);
    drawMap(g, -1, -1);
    int mode = askTrafficMode(4);
    status = applyTraffic(g, mode);
    drawHeader("PRIM'S MST - EMERGENCY CORRIDOR", status);
    drawMap(g, -1, -1);

    double keys[N_LOC], total_min = 0, total_km = 0;
    int parent[N_LOC];
    prims(g, keys, parent);

    for (int i = 1; i < N_LOC; i++) {
        if (parent[i] != -1) {
            Edge* e = findEdge(g, parent[i], i);
            total_min += keys[i];
            if (e) total_km += e->km;
            drawLine(LOCS[parent[i]].x, LOCS[parent[i]].y, LOCS[i].x, LOCS[i].y, C_CYAN, 219, 14);
        }
    }
    drawNodes(g, 0, -1);
    clearRightPanel();
    xy(MAP_W + 4, 4); col(C_GREEN); printf("EMERGENCY MST ACTIVE");
    xy(MAP_W + 4, 6); col(C_WHITE); printf("Total Network: %.1f km", total_km);
    xy(MAP_W + 4, 7); col(C_CYAN);  printf("Total Time:    %d min", (int)llround(total_min));
    xy(MAP_W + 4, 9); col(C_DIM);   printf("Connects all 10 hubs at min");
    xy(MAP_W + 4, 10); printf("live traffic delay.");
    xy(MAP_W + 4, MAP_H + 1); printf("Press Enter for menu...");
    flushIn(); getchar();
}

void runFWSession(Graph* g) {
    cls();
    const char* status = applyTraffic(g, 0);
    drawHeader("FLOYD-WARSHALL - ALL PAIRS", status);
    drawMap(g, -1, -1);
    int mode = askTrafficMode(4);
    status = applyTraffic(g, mode);

    int next[N_LOC][N_LOC];
    floydWarshall(g, next);

    while (1) {
        cls();
        drawHeader("FLOYD-WARSHALL - ROUTE MATRIX", status);
        drawMap(g, -1, -1);
        printLocations(g, 3);
        int s = -1, d = -1;
        showCursor(true);
        xy(MAP_W + 4, 10); col(C_CYAN); printf("Start (-1 exit): ");
        s = readInt();
        if (s == -1) break;
        xy(MAP_W + 4, 11); col(C_CYAN); printf("Dest  (0-9):     ");
        d = readInt();
        showCursor(false);
        if (s < 0 || s >= N_LOC || d < 0 || d >= N_LOC || s == d) continue;

        int path[N_LOC], len = 0;
        if (next[s][d] != -1) {
            int cur = s;
            path[len++] = cur;
            while (cur != d && len < N_LOC) {
                cur = next[cur][d];
                if (cur < 0 || cur >= N_LOC) { len = 0; break; }
                path[len++] = cur;
            }
        }
        drawMap(g, s, d);
        animateRoute(g, path, len);
        showRouteSummary(g, path, len, 0.0);
        xy(MAP_W + 4, MAP_H + 1); col(C_DIM); printf("Press Enter for next query...");
        flushIn(); getchar();
    }
    showCursor(false);
}

int main() {
    hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hCon == INVALID_HANDLE_VALUE || !hCon) return 1;
    SetConsoleOutputCP(437);
    showCursor(false);
    Graph* map = buildDehradunMap();

    while (1) {
        cls();
        const char* status = applyTraffic(map, 0);
        drawHeader("MATRIX NAVIGATOR (DEHRADUN)", status);
        drawMap(map, -1, -1);

        xy(MAP_W + 4, 4);  col(C_YELLOW); printf("NAVIGATION MODES");
        xy(MAP_W + 4, 6);  col(C_WHITE);  printf("1. Live Fastest Route (Dijkstra)");
        xy(MAP_W + 4, 8);  col(C_WHITE);  printf("2. Emergency Grid (Prim's MST)");
        xy(MAP_W + 4, 10); col(C_WHITE);  printf("3. All-Pairs Matrix (Floyd-Warshall)");
        xy(MAP_W + 4, 12); col(C_WHITE);  printf("4. Exit");
        xy(MAP_W + 4, 15); col(C_DIM);    printf("Live map shows real-time");
        xy(MAP_W + 4, 16); col(C_DIM);    printf("traffic by hour & road.");
        xy(MAP_W + 4, 19); col(C_CYAN);   printf("Enter choice (1-4): ");

        showCursor(true);
        int ch = readInt();
        showCursor(false);

        if (ch == 4) break;
        else if (ch == 1) runDijkstraSession(map);
        else if (ch == 2) runPrimsSession(map);
        else if (ch == 3) runFWSession(map);
    }

    showCursor(true);
    cls(); col(C_DEF);
    printf("Exiting Matrix Navigator. Drive safely!\n");
    freeGraph(map);
    return 0;
}
