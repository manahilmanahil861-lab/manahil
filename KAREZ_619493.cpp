#include <iostream>
#include <iomanip>
using namespace std;

const long long MODS = 1000000007;
const long long MODW = 1000003;
const int MAXN = 20;
const int MAXM = 16;
const int MAXR = 25;
const int MAXC = 25;
const int MAXNR = 10;
const int MAXP = 45;
const int MAXB = 700;
const int MAXW = 30;
const char DIRS[8][5] = {"NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"};

// ===================== PART 0: generator, parameters, signatures =====================

// Moves the generator one step. Input: state (changed). Output: the new state.
long long nextRandom(long long& state) {
    state = (state * 48271) % 2147483647;
    return state;
}

// Gives a random whole number from lo to hi. Input: state (changed), lo, hi.
int rnd(long long& state, int lo, int hi) {
    return lo + (int)(nextRandom(state) % (hi - lo + 1));
}

// Starts random numbers for part p of this ID. Input: id, p. Output: state, warmed up.
void startPart(long long& state, long long id, int p) {
    state = id * 10 + p;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

// Adds one number x (x >= 0) into the signature S. Input: S, x. Output: S changed.
void addSig(long long& S, long long x) {
    S = (S * 31 + x) % MODS;
}

// Fills prm[0..12] with N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K from the ID.
void makeParams(long long id, int prm[]) {
    prm[0] = 12 + (int)(id % 7);
    prm[1] = 40 + (int)(id % 31);
    prm[2] = (int)(id % 2);
    prm[3] = 10 + (int)(id % 6);
    prm[4] = 12000 + 500 * (int)(id % 13);
    prm[5] = 12 + (int)(id % 5);
    prm[6] = 16 + (int)((id / 10) % 7);
    prm[7] = 5 + (int)((id / 100) % 3);
    prm[8] = (int)(id % 8);
    prm[9] = 2 + (int)((id / 1000) % 3);
    prm[10] = 3 + (int)((id / 10000) % 4);
    prm[11] = 6 + (int)((id / 7) % 3);
    prm[12] = 20 + (int)(id % 11);
}

// Makes the P0 signature from the 13 parameters. Input: prm. Output: signature.
long long sigParams(const int prm[]) {
    long long S = 0;
    for (int i = 0; i < 13; i++) addSig(S, prm[i]);
    return S;
}

// Prints the 13 parameters and the P0 signature.
void printParams(const int prm[], long long sig) {
    const char names[13][4] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};
    for (int i = 0; i < 13; i++) cout << names[i] << " = " << prm[i] << "\n";
    cout << "P0 SIGNATURE = " << sig << "\n";
}

// Runs Part 0 for an ID. Input: id, show (print or not). Output: the P0 signature.
long long runParams(long long id, bool show) {
    int prm[13];
    makeParams(id, prm);
    long long sig = sigParams(prm);
    if (show) printParams(prm, sig);
    return sig;
}

// ===================== PART 1: the people of the valley =====================

// Gives the type letter for a roll t from 1 to 100.
char typeFromRoll(int t) {
    if (t <= 8) return 'H';
    if (t <= 20) return 'S';
    if (t <= 40) return 'F';
    return 'R';
}

// Gives the size range and litres per unit for a type. Outputs: lo, hi, rate.
void typeInfo(char tp, int& lo, int& hi, int& rate) {
    if (tp == 'H') { lo = 50; hi = 400; rate = 120; }
    else if (tp == 'S') { lo = 200; hi = 1500; rate = 20; }
    else if (tp == 'R') { lo = 300; hi = 6000; rate = 75; }
    else { lo = 5; hi = 60; rate = 3000; }
}

// Gives the type number H=1, S=2, R=3, F=4.
int typeNumber(char tp) {
    if (tp == 'H') return 1;
    if (tp == 'S') return 2;
    if (tp == 'R') return 3;
    return 4;
}

// Tells if a code c is the same as one of the first count codes.
bool codeUsed(const char codes[][7], int count, const char c[]) {
    for (int i = 0; i < count; i++) {
        bool same = true;
        for (int j = 0; j < 6; j++) {
            if (codes[i][j] != c[j]) same = false;
        }
        if (same) return true;
    }
    return false;
}

// Draws one code like KD-417 into c, using the random numbers in the exact order.
void drawCode(long long& st, char c[]) {
    c[0] = (char)('A' + rnd(st, 0, 25));
    c[1] = (char)('A' + rnd(st, 0, 25));
    c[2] = '-';
    int num = rnd(st, 100, 999);
    c[3] = (char)('0' + num / 100);
    c[4] = (char)('0' + (num / 10) % 10);
    c[5] = (char)('0' + num % 10);
    c[6] = '\0';
}

// Makes all N mohallas for this ID. Outputs: type, size, code, location, demand, total D.
void makePeople(long long id, int N, char tp[], int sz[], char codes[][7], int lr[], int lc[], long long dem[], long long& D) {
    long long st;
    startPart(st, id, 1);
    D = 0;
    for (int i = 0; i < N; i++) {
        int lo, hi, rate;
        tp[i] = typeFromRoll(rnd(st, 1, 100));
        typeInfo(tp[i], lo, hi, rate);
        sz[i] = rnd(st, lo, hi);
        char c[7];
        do {
            drawCode(st, c);
        } while (codeUsed(codes, i, c));
        for (int j = 0; j < 7; j++) codes[i][j] = c[j];
        lr[i] = rnd(st, 0, 99);
        lc[i] = rnd(st, 0, 99);
        dem[i] = (long long)sz[i] * rate;
        D += dem[i];
    }
}

// Makes the P1 signature from the people data.
long long sigPeople(int N, const char tp[], const int sz[], const char codes[][7], const int lr[], const int lc[], const long long dem[], long long D) {
    long long S = 0;
    for (int i = 0; i < N; i++) {
        addSig(S, typeNumber(tp[i]));
        addSig(S, sz[i]);
        for (int j = 0; j < 6; j++) addSig(S, (int)codes[i][j]);
        addSig(S, lr[i]);
        addSig(S, lc[i]);
        addSig(S, dem[i]);
    }
    addSig(S, D);
    return S;
}

// Prints the people table, the totals per type, D and the P1 signature.
void printPeople(int N, const char tp[], const int sz[], const char codes[][7], const int lr[], const int lc[], const long long dem[], long long D, long long sig) {
    cout << "No  Code    Type  Size    Demand   Location\n";
    for (int i = 0; i < N; i++) {
        cout << setw(2) << (i + 1) << "  " << codes[i] << "  " << tp[i] << "  " << setw(5) << sz[i]
             << "  " << setw(9) << dem[i] << "  (" << lr[i] << ", " << lc[i] << ")\n";
    }
    const char order[4] = {'H', 'S', 'R', 'F'};
    for (int k = 0; k < 4; k++) {
        int cnt = 0;
        long long total = 0;
        for (int i = 0; i < N; i++) {
            if (tp[i] == order[k]) { cnt++; total += dem[i]; }
        }
        cout << "Type " << order[k] << ": " << cnt << " mohallas, total demand " << total << "\n";
    }
    cout << "Total demand D = " << D << "\n";
    cout << "P1 SIGNATURE = " << sig << "\n";
}

// Runs Part 1 for an ID. Output: the P1 signature.
long long runPeople(long long id, bool show) {
    int prm[13];
    makeParams(id, prm);
    int N = prm[0];
    char tp[MAXN], codes[MAXN][7];
    int sz[MAXN], lr[MAXN], lc[MAXN];
    long long dem[MAXN], D;
    makePeople(id, N, tp, sz, codes, lr, lc, dem, D);
    long long sig = sigPeople(N, tp, sz, codes, lr, lc, dem, D);
    if (show) printPeople(N, tp, sz, codes, lr, lc, dem, D, sig);
    return sig;
}

// ===================== PART 2: sharing the water =====================

// Tells if mohalla a is served before mohalla b in Policy A.
bool beforeA(int a, int b, const char tp[], const long long dem[], int VAR) {
    int ra = typeNumber(tp[a]), rb = typeNumber(tp[b]);
    if (ra != rb) return ra < rb;
    if (dem[a] != dem[b]) return (VAR == 0) ? (dem[a] < dem[b]) : (dem[a] > dem[b]);
    return a < b;
}

// Makes the serving order of Policy A with selection sort. Output: order (mohalla numbers).
void sortServing(int N, int order[], const char tp[], const long long dem[], int VAR) {
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++) {
            if (beforeA(order[j], order[best], tp, dem, VAR)) best = j;
        }
        int t = order[i];
        order[i] = order[best];
        order[best] = t;
    }
}

// Policy A: gives full demand in serving order until the water ends. Output: out.
void shareA(int N, long long V, const int order[], const long long dem[], long long out[]) {
    long long left = V;
    for (int k = 0; k < N; k++) {
        int i = order[k];
        out[i] = (left >= dem[i]) ? dem[i] : left;
        left -= out[i];
    }
}

// Policy B (largest remainder) between the mohallas idx[0..cnt-1] (increasing numbers).
// Shares V litres in proportion to demand. Output: out[idx[k]].
void shareProp(int cnt, const int idx[], const long long dem[], long long V, long long out[]) {
    long long total = 0, used = 0, rem[MAXN];
    for (int k = 0; k < cnt; k++) total += dem[idx[k]];
    if (total == 0) return;
    for (int k = 0; k < cnt; k++) {
        out[idx[k]] = V * dem[idx[k]] / total;
        rem[k] = V * dem[idx[k]] % total;
        used += out[idx[k]];
    }
    long long left = V - used;
    for (long long t = 0; t < left; t++) {
        int best = 0;
        for (int k = 1; k < cnt; k++) {
            if (rem[k] > rem[best]) best = k;
        }
        out[idx[best]] += 1;
        rem[best] = -1;
    }
}

// Policy C (my own): hospitals first; the rest is shared in proportion to demand.
void shareC(int N, long long V, const char tp[], const long long dem[], long long out[]) {
    int hosp[MAXN], other[MAXN], nh = 0, no = 0;
    long long dh = 0;
    for (int i = 0; i < N; i++) {
        out[i] = 0;
        if (tp[i] == 'H') { hosp[nh++] = i; dh += dem[i]; }
        else other[no++] = i;
    }
    if (V <= dh) {
        shareProp(nh, hosp, dem, V, out);
        return;
    }
    for (int k = 0; k < nh; k++) out[hosp[k]] = dem[hosp[k]];
    shareProp(no, other, dem, V - dh, out);
}

// Computes FULL, ZERO, MIN% and AVG% of one policy. Output: m[0..3].
void measures(int N, const long long d[], const long long a[], long long m[]) {
    long long sum = 0;
    m[0] = 0; m[1] = 0; m[2] = 1000;
    for (int i = 0; i < N; i++) {
        long long pct = a[i] * 100 / d[i];
        if (a[i] == d[i]) m[0]++;
        if (a[i] == 0) m[1]++;
        if (pct < m[2]) m[2] = pct;
        sum += pct;
    }
    m[3] = sum / N;
}

// Copies the demands and sorts them from small to large (insertion sort).
void sortAscending(int N, const long long src[], long long dst[]) {
    for (int i = 0; i < N; i++) {
        long long x = src[i];
        int j = i - 1;
        while (j >= 0 && dst[j] > x) { dst[j + 1] = dst[j]; j--; }
        dst[j + 1] = x;
    }
}

// Binary search: counts values <= X in sorted. Output: the answer and comps.
int binarySearch(int N, const long long sorted[], long long X, int& comps) {
    int lo = 0, hi = N;
    comps = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comps++;
        if (sorted[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// Linear search: counts values <= X in sorted. Output: the answer and comps.
int linearSearch(int N, const long long sorted[], long long X, int& comps) {
    int pos = 0;
    comps = 0;
    while (pos < N) {
        comps++;
        if (sorted[pos] > X) break;
        pos++;
    }
    return pos;
}

// Makes the P2 signature.
long long sigShare(int N, long long V, const long long aA[], const long long aB[], const long long mA[], const long long mB[], const long long X[], const int ans[], const int cB[], const int cL[]) {
    long long S = 0;
    addSig(S, V);
    for (int i = 0; i < N; i++) addSig(S, aA[i]);
    for (int i = 0; i < N; i++) addSig(S, aB[i]);
    for (int k = 0; k < 4; k++) addSig(S, mA[k]);
    for (int k = 0; k < 4; k++) addSig(S, mB[k]);
    for (int q = 0; q < 3; q++) {
        addSig(S, X[q]);
        addSig(S, ans[q]);
        addSig(S, cB[q]);
        addSig(S, cL[q]);
    }
    return S;
}

// Prints one line with the four measures of a policy.
void printMeasures(const char name[], const long long m[]) {
    cout << name << ": FULL " << m[0] << ", ZERO " << m[1] << ", MIN% " << m[2] << ", AVG% " << m[3] << "\n";
}

// Prints the whole SHARE output.
void printShare(int N, long long V, const int order[], const long long dem[], const long long aA[], const long long aB[], const long long aC[],
                const long long mA[], const long long mB[], const long long mC[], const long long X[], const int ans[], const int cB[], const int cL[], long long sig) {
    cout << "V = " << V << "\nPolicy A serving order:";
    for (int i = 0; i < N; i++) cout << " " << (order[i] + 1);
    cout << "\nNo     Demand   PolicyA   PolicyB   PolicyC\n";
    for (int i = 0; i < N; i++) {
        cout << setw(2) << (i + 1) << " " << setw(9) << dem[i] << " " << setw(9) << aA[i] << " "
             << setw(9) << aB[i] << " " << setw(9) << aC[i] << "\n";
    }
    printMeasures("Policy A", mA);
    printMeasures("Policy B", mB);
    printMeasures("Policy C", mC);
    for (int q = 0; q < 3; q++) {
        cout << "X" << (q + 1) << " = " << X[q] << ": answer " << ans[q] << ", binary " << cB[q] << " comparisons, linear " << cL[q] << " comparisons\n";
    }
    cout << "P2 SIGNATURE = " << sig << "\n";
}

// Runs Part 2 for an ID. Output: the P2 signature.
long long runShare(long long id, bool show) {
    int prm[13];
    makeParams(id, prm);
    int N = prm[0], order[MAXN], all[MAXN];
    char tp[MAXN], codes[MAXN][7];
    int sz[MAXN], lr[MAXN], lc[MAXN], ans[3], cB[3], cL[3];
    long long dem[MAXN], D, aA[MAXN], aB[MAXN], aC[MAXN], mA[4], mB[4], mC[4], sorted[MAXN], X[3];
    makePeople(id, N, tp, sz, codes, lr, lc, dem, D);
    long long V = D * prm[1] / 100;
    sortServing(N, order, tp, dem, prm[2]);
    shareA(N, V, order, dem, aA);
    for (int i = 0; i < N; i++) all[i] = i;
    shareProp(N, all, dem, V, aB);
    shareC(N, V, tp, dem, aC);
    measures(N, dem, aA, mA);
    measures(N, dem, aB, mB);
    measures(N, dem, aC, mC);
    sortAscending(N, dem, sorted);
    X[0] = V / N; X[1] = 50000; X[2] = 250000;
    for (int q = 0; q < 3; q++) {
        ans[q] = binarySearch(N, sorted, X[q], cB[q]);
        linearSearch(N, sorted, X[q], cL[q]);
    }
    long long sig = sigShare(N, V, aA, aB, mA, mB, X, ans, cB, cL);
    if (show) printShare(N, V, order, dem, aA, aB, aC, mA, mB, mC, X, ans, cB, cL, sig);
    return sig;
}

// ===================== PART 3: the emergency tanker =====================

// Replaces the best group if the current one is strictly better.
void tkUpdate(int M, const int cur[], int best[], int pri, int lit, int& bestP, int& bestL) {
    if (pri > bestP || (pri == bestP && lit < bestL)) {
        bestP = pri;
        bestL = lit;
        for (int i = 0; i < M; i++) best[i] = cur[i];
    }
}

// Version 1: always TAKE then SKIP; checks the capacity only when all are decided.
void tkV1(int idx, int M, int Q, int lit, int pri, const int s[], const int p[], int cur[], int best[], int& bestP, int& bestL, long long& calls) {
    calls++;
    if (idx == M) {
        if (lit <= Q) tkUpdate(M, cur, best, pri, lit, bestP, bestL);
        return;
    }
    cur[idx] = 1;
    tkV1(idx + 1, M, Q, lit + s[idx], pri + p[idx], s, p, cur, best, bestP, bestL, calls);
    cur[idx] = 0;
    tkV1(idx + 1, M, Q, lit, pri, s, p, cur, best, bestP, bestL, calls);
}

// Version 2: like Version 1, but no TAKE call when the request does not fit.
void tkV2(int idx, int M, int Q, int lit, int pri, const int s[], const int p[], int cur[], int best[], int& bestP, int& bestL, long long& calls) {
    calls++;
    if (idx == M) {
        tkUpdate(M, cur, best, pri, lit, bestP, bestL);
        return;
    }
    if (lit + s[idx] <= Q) {
        cur[idx] = 1;
        tkV2(idx + 1, M, Q, lit + s[idx], pri + p[idx], s, p, cur, best, bestP, bestL, calls);
    }
    cur[idx] = 0;
    tkV2(idx + 1, M, Q, lit, pri, s, p, cur, best, bestP, bestL, calls);
}

// Version 3: like Version 2, and returns at once if the best possible total is below the best found.
void tkV3(int idx, int M, int Q, int lit, int pri, const int s[], const int p[], const int suf[], int cur[], int best[], int& bestP, int& bestL, long long& calls) {
    calls++;
    if (pri + suf[idx] < bestP) return;
    if (idx == M) {
        tkUpdate(M, cur, best, pri, lit, bestP, bestL);
        return;
    }
    if (lit + s[idx] <= Q) {
        cur[idx] = 1;
        tkV3(idx + 1, M, Q, lit + s[idx], pri + p[idx], s, p, suf, cur, best, bestP, bestL, calls);
    }
    cur[idx] = 0;
    tkV3(idx + 1, M, Q, lit, pri, s, p, suf, cur, best, bestP, bestL, calls);
}

// Runs one version (1, 2 or 3) on the first M requests with capacity Q.
// Outputs: best flags, best priority, best litres, number of calls.
void tkRun(int ver, int M, int Q, const int s[], const int p[], int best[], int& bestP, int& bestL, long long& calls) {
    int cur[MAXM], suf[MAXM + 1];
    suf[M] = 0;
    for (int i = M - 1; i >= 0; i--) suf[i] = suf[i + 1] + p[i];
    for (int i = 0; i < M; i++) { cur[i] = 0; best[i] = 0; }
    bestP = 0;
    bestL = 0;
    calls = 0;
    if (ver == 1) tkV1(0, M, Q, 0, 0, s, p, cur, best, bestP, bestL, calls);
    else if (ver == 2) tkV2(0, M, Q, 0, 0, s, p, cur, best, bestP, bestL, calls);
    else tkV3(0, M, Q, 0, 0, s, p, suf, cur, best, bestP, bestL, calls);
}

// Tells if two groups (flag arrays) are the same.
bool sameGroup(int M, const int a[], const int b[]) {
    for (int i = 0; i < M; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

// Prints the chosen request numbers of a group.
void printGroup(int M, const int g[]) {
    for (int i = 0; i < M; i++) {
        if (g[i] == 1) cout << " " << (i + 1);
    }
}

// Adds the chosen request numbers, priority, litres to a signature.
void addGroupSig(long long& S, int M, const int g[]) {
    for (int i = 0; i < M; i++) {
        if (g[i] == 1) addSig(S, i + 1);
    }
}

// Runs Part 3 for an ID. Output: the P3 signature.
long long runTanker(long long id, bool show) {
    int prm[13];
    makeParams(id, prm);
    int M = prm[3], Q = prm[4], s[MAXM], p[MAXM], b1[MAXM], b2[MAXM], b3[MAXM], bt[MAXM];
    int P1, L1, P2, L2, P3, L3, PT, LT;
    long long st, c1, c2, c3, ct;
    startPart(st, id, 3);
    for (int j = 0; j < M; j++) {
        s[j] = rnd(st, 10, 90) * 100;
        p[j] = rnd(st, 1, 9);
    }
    tkRun(1, M, Q, s, p, b1, P1, L1, c1);
    tkRun(2, M, Q, s, p, b2, P2, L2, c2);
    tkRun(3, M, Q, s, p, b3, P3, L3, c3);
    bool same = sameGroup(M, b1, b2) && sameGroup(M, b1, b3);
    int Q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    tkRun(2, 4, Q4, s, p, bt, PT, LT, ct);
    long long S = 0;
    for (int j = 0; j < M; j++) { addSig(S, s[j]); addSig(S, p[j]); }
    addGroupSig(S, M, b1);
    addSig(S, P1); addSig(S, L1); addSig(S, c1); addSig(S, c2); addSig(S, c3); addSig(S, Q4);
    addGroupSig(S, 4, bt);
    addSig(S, PT); addSig(S, LT); addSig(S, ct);
    if (show) {
        cout << "No  Litres  Priority\n";
        for (int j = 0; j < M; j++) cout << setw(2) << (j + 1) << "  " << setw(6) << s[j] << "  " << setw(4) << p[j] << "\n";
        cout << "Best group:";
        printGroup(M, b1);
        cout << "\nLitres " << L1 << " of " << Q << ", priority " << P1 << "\n";
        cout << "Calls: Version 1 = " << c1 << ", Version 2 = " << c2 << ", Version 3 = " << c3 << "\n";
        cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << "\n";
        cout << "Small test: Q4 = " << Q4 << ", best group:";
        printGroup(4, bt);
        cout << " (" << LT << " litres, priority " << PT << "), " << ct << " calls\n";
        cout << "P3 SIGNATURE = " << S << "\n";
    }
    return S;
}

// ===================== PART 4: the map =====================

// Own absolute value function.
int myAbs(int x) {
    return (x < 0) ? -x : x;
}

// Step 1: raw heights, row by row.
void rawHeights(long long& st, int R, int C, int h[][MAXC]) {
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) h[r][c] = rnd(st, 0, 499);
    }
}

// Step 2: smoothing SM times, always using a second array.
void smoothRounds(int R, int C, int SM, int h[][MAXC]) {
    int nw[MAXR][MAXC];
    for (int round = 0; round < SM; round++) {
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                int sum = h[r][c], cnt = 1;
                if (r > 0) { sum += h[r - 1][c]; cnt++; }
                if (r < R - 1) { sum += h[r + 1][c]; cnt++; }
                if (c > 0) { sum += h[r][c - 1]; cnt++; }
                if (c < C - 1) { sum += h[r][c + 1]; cnt++; }
                nw[r][c] = sum / cnt;
            }
        }
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) h[r][c] = nw[r][c];
        }
    }
}

// Step 3: valley shape around a random centre.
void addValley(long long& st, int R, int C, int h[][MAXC]) {
    int cr = rnd(st, 0, R - 1);
    int cc = rnd(st, 0, C - 1);
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) h[r][c] += 12 * (myAbs(r - cr) + myAbs(c - cc));
    }
}

// Steps 4 and 5: marks count free cells with mark ('W' well or '#' rock).
void placeMarks(long long& st, int R, int C, int count, char mark, char feat[][MAXC]) {
    for (int k = 0; k < count; k++) {
        int r, c;
        do {
            r = rnd(st, 0, R - 1);
            c = rnd(st, 0, C - 1);
        } while (feat[r][c] != '.');
        feat[r][c] = mark;
    }
}

// Step 6: storm. Output: rain in mm for every cell (0 on rocks and when negative).
void makeStorm(long long& st, int R, int C, const char feat[][MAXC], int rain[][MAXC]) {
    int sr = rnd(st, 0, R - 1);
    int sc = rnd(st, 0, C - 1);
    int P = rnd(st, 60, 120);
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            int v = P - 6 * (myAbs(r - sr) + myAbs(c - sc));
            if (v < 0 || feat[r][c] == '#') v = 0;
            rain[r][c] = v;
        }
    }
}

// Builds the whole map in the exact order. Outputs: heights, features, rain.
void generateMap(long long id, int R, int C, int SM, int KW, int KB, int h[][MAXC], char feat[][MAXC], int rain[][MAXC]) {
    long long st;
    startPart(st, id, 4);
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) feat[r][c] = '.';
    }
    rawHeights(st, R, C, h);
    smoothRounds(R, C, SM, h);
    addValley(st, R, C, h);
    placeMarks(st, R, C, KW, 'W', feat);
    placeMarks(st, R, C, KB, '#', feat);
    makeStorm(st, R, C, feat, rain);
}

// Turns a direction letter into a row step and a column step.
void dirStep(char ch, int& dr, int& dc) {
    dr = 0;
    dc = 0;
    if (ch == 'N') dr = -1;
    else if (ch == 'S') dr = 1;
    else if (ch == 'E') dc = 1;
    else dc = -1;
}

// Tells if water at (r, c) flows on; if yes (nr, nc) is the lowest neighbour (first in direction order).
bool flowsTo(int r, int c, int R, int C, int DIR, const int h[][MAXC], const char feat[][MAXC], int& nr, int& nc) {
    if (feat[r][c] == 'W') return false;
    int bestH = 1000000;
    for (int k = 0; k < 4; k++) {
        int dr, dc;
        dirStep(DIRS[DIR][k], dr, dc);
        int xr = r + dr, xc = c + dc;
        if (xr < 0 || xr >= R || xc < 0 || xc >= C) continue;
        if (feat[xr][xc] == '#') continue;
        if (h[xr][xc] < bestH) { bestH = h[xr][xc]; nr = xr; nc = xc; }
    }
    return bestH < h[r][c];
}

// Recursive sink finder WITH memory. Outputs: sink row sr and sink column sc; counts every call.
void findSinkMemo(int r, int c, int R, int C, int DIR, const int h[][MAXC], const char feat[][MAXC], int memR[][MAXC], int memC[][MAXC], int& sr, int& sc, long long& calls) {
    calls++;
    if (memR[r][c] != -1) {
        sr = memR[r][c];
        sc = memC[r][c];
        return;
    }
    int nr, nc;
    if (flowsTo(r, c, R, C, DIR, h, feat, nr, nc)) {
        findSinkMemo(nr, nc, R, C, DIR, h, feat, memR, memC, sr, sc, calls);
    } else {
        sr = r;
        sc = c;
    }
    memR[r][c] = sr;
    memC[r][c] = sc;
}

// Recursive sink finder WITHOUT memory. Outputs: sink row sr and sink column sc; counts every call.
void findSinkPlain(int r, int c, int R, int C, int DIR, const int h[][MAXC], const char feat[][MAXC], int& sr, int& sc, long long& calls) {
    calls++;
    int nr, nc;
    if (flowsTo(r, c, R, C, DIR, h, feat, nr, nc)) {
        findSinkPlain(nr, nc, R, C, DIR, h, feat, sr, sc, calls);
    } else {
        sr = r;
        sc = c;
    }
}

// Finds the sink of every non-rock cell, row by row, with and without memory.
void flowAll(int R, int C, int DIR, const int h[][MAXC], const char feat[][MAXC], int sinkR[][MAXC], int sinkC[][MAXC], long long& callsM, long long& callsP) {
    callsM = 0;
    callsP = 0;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) { sinkR[r][c] = -1; sinkC[r][c] = -1; }
    }
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (feat[r][c] == '#') continue;
            int a, b;
            findSinkMemo(r, c, R, C, DIR, h, feat, sinkR, sinkC, a, b, callsM);
            findSinkPlain(r, c, R, C, DIR, h, feat, a, b, callsP);
        }
    }
}

// Tells if sink 1 comes before sink 2: lower height first, then smaller row, then smaller column.
bool sinkBefore(int r1, int c1, int r2, int c2, const int h[][MAXC]) {
    if (h[r1][c1] != h[r2][c2]) return h[r1][c1] < h[r2][c2];
    if (r1 != r2) return r1 < r2;
    return c1 < c2;
}

// Lists all sinks, sorted by name order. Outputs: bR, bC. Returns the number of basins.
int listBasins(int R, int C, const int h[][MAXC], const char feat[][MAXC], const int sinkR[][MAXC], const int sinkC[][MAXC], int bR[], int bC[]) {
    int nb = 0;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (feat[r][c] != '#' && sinkR[r][c] == r && sinkC[r][c] == c) {
                bR[nb] = r;
                bC[nb] = c;
                nb++;
            }
        }
    }
    for (int i = 1; i < nb; i++) {
        int r = bR[i], c = bC[i], j = i - 1;
        while (j >= 0 && sinkBefore(r, c, bR[j], bC[j], h)) {
            bR[j + 1] = bR[j];
            bC[j + 1] = bC[j];
            j--;
        }
        bR[j + 1] = r;
        bC[j + 1] = c;
    }
    return nb;
}

// Gives the basin name for index i: A..Z then a..z.
char basinName(int i) {
    if (i < 26) return (char)('A' + i);
    if (i < 52) return (char)('a' + (i - 26));
    return '*';
}

// Fills the basin map, the number of cells and the water of each basin.
void assignBasins(int R, int C, const char feat[][MAXC], const int rain[][MAXC], const int sinkR[][MAXC], const int sinkC[][MAXC], int nb, const int bR[], const int bC[], char bmap[][MAXC], int cells[], long long water[]) {
    for (int b = 0; b < nb; b++) { cells[b] = 0; water[b] = 0; }
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (feat[r][c] == '#') { bmap[r][c] = '#'; continue; }
            int idx = 0;
            while (bR[idx] != sinkR[r][c] || bC[idx] != sinkC[r][c]) idx++;
            bmap[r][c] = basinName(idx);
            cells[idx]++;
            water[idx] += (long long)rain[r][c] * 200;
        }
    }
}

// Does the whole analysis of a map: flow, basins, names, cells, water, call counts.
void analyzeMap(int R, int C, int DIR, const int h[][MAXC], const char feat[][MAXC], const int rain[][MAXC], char bmap[][MAXC], int& nb, int bR[], int bC[], int cells[], long long water[], long long& callsM, long long& callsP) {
    int sinkR[MAXR][MAXC], sinkC[MAXR][MAXC];
    flowAll(R, C, DIR, h, feat, sinkR, sinkC, callsM, callsP);
    nb = listBasins(R, C, h, feat, sinkR, sinkC, bR, bC);
    assignBasins(R, C, feat, rain, sinkR, sinkC, nb, bR, bC, bmap, cells, water);
}

// Prints the height map.
void printHeights(int R, int C, const int h[][MAXC]) {
    cout << "Height map:\n";
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) cout << setw(5) << h[r][c];
        cout << "\n";
    }
}

// Prints the flow map: ^ > v < arrows, o sink, W well, # rock.
void printFlow(int R, int C, int DIR, const int h[][MAXC], const char feat[][MAXC]) {
    cout << "Flow map:\n";
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            int nr, nc;
            char ch = 'o';
            if (feat[r][c] == '#') ch = '#';
            else if (feat[r][c] == 'W') ch = 'W';
            else if (flowsTo(r, c, R, C, DIR, h, feat, nr, nc)) {
                if (nr < r) ch = '^';
                else if (nr > r) ch = 'v';
                else if (nc > c) ch = '>';
                else ch = '<';
            }
            cout << ch;
        }
        cout << "\n";
    }
}

// Prints the basin map.
void printBasinMap(int R, int C, const char bmap[][MAXC]) {
    cout << "Basin map:\n";
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) cout << bmap[r][c];
        cout << "\n";
    }
}

// Prints the basin table and the call counts.
void printBasinTable(int nb, const int bR[], const int bC[], const int h[][MAXC], const char feat[][MAXC], const int cells[], const long long water[], long long callsM, long long callsP) {
    cout << "Basin  Sink(r,c)  Height  Kind     Cells  Water(litres)\n";
    for (int b = 0; b < nb; b++) {
        cout << setw(3) << basinName(b) << "    (" << setw(2) << bR[b] << "," << setw(2) << bC[b] << ")  " << setw(6) << h[bR[b]][bC[b]]
             << "  " << (feat[bR[b]][bC[b]] == 'W' ? "WELL   " : "NATURAL") << "  " << setw(5) << cells[b] << "  " << setw(12) << water[b] << "\n";
    }
    cout << "Calls with memory: " << callsM << "\nCalls without memory: " << callsP << "\n";
}

// Makes the P4 signature.
long long sigMap(int R, int C, const int h[][MAXC], const char bmap[][MAXC], int nb, const int bR[], const int bC[], const int cells[], const long long water[], long long callsM, long long callsP) {
    long long S = 0;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) addSig(S, h[r][c]);
    }
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) addSig(S, (int)bmap[r][c]);
    }
    for (int b = 0; b < nb; b++) {
        addSig(S, bR[b]);
        addSig(S, bC[b]);
        addSig(S, cells[b]);
        addSig(S, water[b]);
    }
    addSig(S, callsM);
    addSig(S, callsP);
    return S;
}

// Runs Part 4 for an ID. Outputs: basin map, water per basin, number of basins. Returns P4 signature.
long long runMapFull(long long id, bool show, char bmap[][MAXC], long long water[], int& nb) {
    int prm[13];
    makeParams(id, prm);
    int R = prm[5], C = prm[6], h[MAXR][MAXC], rain[MAXR][MAXC], bR[MAXB], bC[MAXB], cells[MAXB];
    char feat[MAXR][MAXC];
    long long callsM, callsP;
    generateMap(id, R, C, prm[7], prm[9], prm[10], h, feat, rain);
    analyzeMap(R, C, prm[8], h, feat, rain, bmap, nb, bR, bC, cells, water, callsM, callsP);
    long long sig = sigMap(R, C, h, bmap, nb, bR, bC, cells, water, callsM, callsP);
    if (show) {
        printHeights(R, C, h);
        printFlow(R, C, prm[8], h, feat);
        printBasinMap(R, C, bmap);
        printBasinTable(nb, bR, bC, h, feat, cells, water, callsM, callsP);
        cout << "P4 SIGNATURE = " << sig << "\n";
    }
    return sig;
}

// Runs Part 4 and keeps only the signature.
long long runMap(long long id, bool show) {
    char bmap[MAXR][MAXC];
    long long water[MAXB];
    int nb;
    return runMapFull(id, show, bmap, water, nb);
}

// ===================== PART 5: reservoirs and pipes =====================

// Makes the pipe matrix A with the exact random rules.
void makeAdjacency(long long id, int NR, long long A[][MAXNR]) {
    long long st;
    startPart(st, id, 5);
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) A[i][j] = 0;
    }
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (rnd(st, 1, 100) <= 40) { A[u][v] = 1; A[v][u] = 1; }
        }
    }
    for (int v = 1; v < NR; v++) {
        bool has = false;
        for (int u = 0; u < v; u++) {
            if (A[u][v] == 1) has = true;
        }
        if (!has) { A[v - 1][v] = 1; A[v][v - 1] = 1; }
    }
}

// Makes the pipe list (first letter, then second). Outputs: pu, pv. Returns the number of pipes.
int listPipes(int NR, const long long A[][MAXNR], int pu[], int pv[]) {
    int np = 0;
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (A[u][v] == 1) { pu[np] = u; pv[np] = v; np++; }
        }
    }
    return np;
}

// Multiplies two n x n matrices: Z = X x Y. If mod > 0 every step uses % mod.
void matMul(int n, const long long X[][MAXNR], const long long Y[][MAXNR], long long Z[][MAXNR], long long mod) {
    long long tmp[MAXNR][MAXNR];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long s = 0;
            for (int k = 0; k < n; k++) {
                long long x = X[i][k] * Y[k][j];
                if (mod > 0) x %= mod;
                s += x;
                if (mod > 0) s %= mod;
            }
            tmp[i][j] = s;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) Z[i][j] = tmp[i][j];
    }
}

// Method 1: W = A, then K-1 times W = W x A. Counts the multiplications.
void powerRepeated(int n, const long long A[][MAXNR], int K, long long W[][MAXNR], long long& mults) {
    mults = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) W[i][j] = A[i][j];
    }
    for (int step = 1; step < K; step++) {
        matMul(n, W, A, W, MODW);
        mults++;
    }
}

// Method 2 (recursive): res = A^k with squaring. Counts the multiplications.
void powerRec(int n, const long long A[][MAXNR], int k, long long res[][MAXNR], long long& mults) {
    if (k == 1) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) res[i][j] = A[i][j];
        }
        return;
    }
    long long half[MAXNR][MAXNR];
    powerRec(n, A, k / 2, half, mults);
    matMul(n, half, half, res, MODW);
    mults++;
    if (k % 2 == 1) {
        matMul(n, res, A, res, MODW);
        mults++;
    }
}

// Builds the n x n Laplacian matrix L (degrees on the diagonal, -1 for a pipe).
void buildLaplacian(int n, int np, const int pu[], const int pv[], long long L[][MAXNR]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) L[i][j] = 0;
    }
    for (int e = 0; e < np; e++) {
        L[pu[e]][pu[e]]++;
        L[pv[e]][pv[e]]++;
        L[pu[e]][pv[e]]--;
        L[pv[e]][pu[e]]--;
    }
}

// Recursive determinant of the s x s top-left part of m. Counts every call.
long long detRec(int s, const long long m[][MAXNR], long long& calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0;
    for (int col = 0; col < s; col++) {
        long long sub[MAXNR][MAXNR];
        for (int r = 1; r < s; r++) {
            int k = 0;
            for (int c = 0; c < s; c++) {
                if (c != col) { sub[r - 1][k] = m[r][c]; k++; }
            }
        }
        long long d = detRec(s - 1, sub, calls);
        if (col % 2 == 0) total += m[0][col] * d;
        else total -= m[0][col] * d;
    }
    return total;
}

// Recursive visit: marks every reservoir reachable from u using only the chosen pipes.
void visitRec(int u, int k, const int chosen[], const int pu[], const int pv[], int vis[]) {
    vis[u] = 1;
    for (int j = 0; j < k; j++) {
        int e = chosen[j];
        if (pu[e] == u && vis[pv[e]] == 0) visitRec(pv[e], k, chosen, pu, pv, vis);
        else if (pv[e] == u && vis[pu[e]] == 0) visitRec(pu[e], k, chosen, pu, pv, vis);
    }
}

// Recursive: makes every group of need pipes (increasing numbers) and tests if it connects all n reservoirs.
void pickGroups(int start, int picked, int need, int n, int np, const int pu[], const int pv[], int chosen[], long long& checked, long long& plans) {
    if (picked == need) {
        int vis[MAXNR];
        checked++;
        for (int i = 0; i < n; i++) vis[i] = 0;
        visitRec(0, need, chosen, pu, pv, vis);
        bool all = true;
        for (int i = 0; i < n; i++) {
            if (vis[i] == 0) all = false;
        }
        if (all) plans++;
        return;
    }
    for (int e = start; e < np; e++) {
        chosen[picked] = e;
        pickGroups(e + 1, picked + 1, need, n, np, pu, pv, chosen, checked, plans);
    }
}

// Counts the pipe plans in both ways. Outputs: plans and det calls (determinant), groups checked and plans (groups).
void countPlans(int n, int np, const int pu[], const int pv[], long long& detPlans, long long& detCalls, long long& groups, long long& plansG) {
    long long L[MAXNR][MAXNR];
    int chosen[MAXP];
    buildLaplacian(n, np, pu, pv, L);
    detCalls = 0;
    detPlans = (n <= 1) ? 1 : detRec(n - 1, L, detCalls);
    groups = 0;
    plansG = 0;
    pickGroups(0, 0, n - 1, n, np, pu, pv, chosen, groups, plansG);
}

// Makes the P5 signature.
long long sigPipes(int NR, int np, const int pu[], const int pv[], const long long W[][MAXNR], long long m1, long long m2, long long dp, long long dc, long long gc, long long gp) {
    long long S = 0;
    addSig(S, NR);
    addSig(S, np);
    for (int e = 0; e < np; e++) { addSig(S, pu[e]); addSig(S, pv[e]); }
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) addSig(S, W[i][j]);
    }
    addSig(S, m1); addSig(S, m2); addSig(S, dp); addSig(S, dc); addSig(S, gc); addSig(S, gp);
    return S;
}

// Prints an n x n matrix with a title.
void printMatrix(const char title[], int n, const long long X[][MAXNR]) {
    cout << title << "\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(8) << X[i][j];
        cout << "\n";
    }
}

// Prints the PIPES output.
void printPipes(int NR, int np, const int pu[], const int pv[], const long long A[][MAXNR], const long long A2[][MAXNR], const long long W[][MAXNR], long long m1, long long m2, long long dp, long long dc, long long gc, long long gp, long long sig) {
    cout << np << " pipes:";
    for (int e = 0; e < np; e++) cout << " " << (char)('A' + pu[e]) << (char)('A' + pv[e]);
    cout << "\n";
    printMatrix("Matrix A:", NR, A);
    cout << "Diagonal of A^2:";
    for (int i = 0; i < NR; i++) cout << " " << A2[i][i];
    cout << "\nPipes at each reservoir:";
    for (int i = 0; i < NR; i++) {
        int deg = 0;
        for (int j = 0; j < NR; j++) deg += (int)A[i][j];
        cout << " " << (char)('A' + i) << "=" << deg;
    }
    cout << "\n";
    printMatrix("Matrix W = A^K (mod 1000003):", NR, W);
    cout << "Multiplications: " << m1 << " (Method 1) and " << m2 << " (Method 2)\n";
    cout << "Plans: " << dp << " by determinant (det calls " << dc << "), " << gp << " by groups (groups checked " << gc << ")\n";
    cout << "P5 SIGNATURE = " << sig << "\n";
}

// Tells if two n x n matrices are equal.
bool sameMatrixText(int n, const long long X[][MAXNR], const long long Y[][MAXNR]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (X[i][j] != Y[i][j]) return false;
        }
    }
    return true;
}

// Runs Part 5 for an ID. Output: the P5 signature.
long long runPipes(long long id, bool show) {
    int prm[13];
    makeParams(id, prm);
    int NR = prm[11], K = prm[12], pu[MAXP], pv[MAXP];
    long long A[MAXNR][MAXNR], A2[MAXNR][MAXNR], W1[MAXNR][MAXNR], W2[MAXNR][MAXNR];
    long long m1, m2, dp, dc, gc, gp;
    makeAdjacency(id, NR, A);
    int np = listPipes(NR, A, pu, pv);
    matMul(NR, A, A, A2, 0);
    powerRepeated(NR, A, K, W1, m1);
    m2 = 0;
    powerRec(NR, A, K, W2, m2);
    countPlans(NR, np, pu, pv, dp, dc, gc, gp);
    long long sig = sigPipes(NR, np, pu, pv, W2, m1, m2, dp, dc, gc, gp);
    if (show) {
        printPipes(NR, np, pu, pv, A, A2, W2, m1, m2, dp, dc, gc, gp, sig);
        cout << "Both multiplication methods give the same matrix: " << (sameMatrixText(NR, W1, W2) ? "YES" : "NO") << "\n";
    }
    return sig;
}

// ===================== PART 6: the control room =====================

// Writes a whole number as digits into rep at position p (p moves on).
void putNumber(char rep[], int& p, int v) {
    if (v >= 10) putNumber(rep, p, v / 10);
    rep[p] = (char)('0' + v % 10);
    p++;
}

// Run-length encodes one row (count only if more than 1). Returns the new position.
int encodeRow(const char row[], int C, char rep[], int p) {
    int c = 0;
    while (c < C) {
        int run = 1;
        while (c + run < C && row[c + run] == row[c]) run++;
        if (run > 1) putNumber(rep, p, run);
        rep[p] = row[c];
        p++;
        c += run;
    }
    return p;
}

// Builds the SMS report text KAREZ<id>:row/row/... Returns its length.
int buildReport(long long id, int R, int C, const char bmap[][MAXC], char rep[]) {
    const char head[6] = {'K', 'A', 'R', 'E', 'Z', '\0'};
    int p = 0;
    for (int i = 0; i < 5; i++) { rep[p] = head[i]; p++; }
    long long t = id;
    for (int d = 5; d >= 0; d--) { rep[p + d] = (char)('0' + t % 10); t /= 10; }
    p += 6;
    rep[p] = ':';
    p++;
    for (int r = 0; r < R; r++) {
        p = encodeRow(bmap[r], C, rep, p);
        if (r < R - 1) { rep[p] = '/'; p++; }
    }
    rep[p] = '\0';
    return p;
}

// Computes the hash of the report text.
long long hashText(const char s[], int len) {
    long long h = 0;
    for (int i = 0; i < len; i++) h = (h * 131 + (int)s[i]) % MODS;
    return h;
}

// Decodes the report back into a map and compares it with bmap. Returns true if equal.
bool roundTrip(const char rep[], int R, int C, const char bmap[][MAXC]) {
    int p = 0;
    while (rep[p] != '\0' && rep[p] != ':') p++;
    if (rep[p] == '\0') return false;
    p++;
    for (int r = 0; r < R; r++) {
        int c = 0;
        while (rep[p] != '\0' && rep[p] != '/') {
            int cnt = 0;
            while (rep[p] >= '0' && rep[p] <= '9') { cnt = cnt * 10 + (rep[p] - '0'); p++; }
            if (cnt == 0) cnt = 1;
            char ch = rep[p];
            p++;
            for (int k = 0; k < cnt; k++) {
                if (c >= C || bmap[r][c] != ch) return false;
                c++;
            }
        }
        if (c != C) return false;
        if (r < R - 1) {
            if (rep[p] != '/') return false;
            p++;
        }
    }
    return rep[p] == '\0';
}

// Basin supply: gives each mohalla its water. Outputs: basin letter mb, litres got, delivered, cut off, left.
void basinSupply(int N, int R, int C, const char bmap[][MAXC], const long long water[], int nb, const int lr[], const int lc[], const long long dem[], char mb[], long long got[], long long& delivered, int& cut, long long& left) {
    delivered = 0;
    cut = 0;
    left = 0;
    for (int i = 0; i < N; i++) {
        mb[i] = bmap[lr[i] * R / 100][lc[i] * C / 100];
        got[i] = 0;
        if (mb[i] == '#') cut++;
    }
    for (int b = 0; b < nb; b++) {
        int idx[MAXN], cnt = 0;
        long long tot = 0;
        for (int i = 0; i < N; i++) {
            if (mb[i] == basinName(b)) { idx[cnt] = i; cnt++; tot += dem[i]; }
        }
        if (tot <= water[b]) {
            for (int k = 0; k < cnt; k++) got[idx[k]] = dem[idx[k]];
            left += water[b] - tot;
        } else {
            shareProp(cnt, idx, dem, water[b], got);
        }
    }
    for (int i = 0; i < N; i++) delivered += got[i];
}

// Prints the REPORT output: SMS facts, the supply table, the totals.
void printReport(const char rep[], int len, int sms, long long hv, bool ok, int N, const char codes[][7], const char mb[], const long long dem[], const long long got[], long long delivered, int cut, long long left, long long sig) {
    cout << "Report: " << rep << "\n";
    cout << "Length " << len << ", SMS needed " << sms << ", hash " << hv << ", ROUND TRIP: " << (ok ? "OK" : "FAILED") << "\n";
    cout << "No  Code    Basin    Demand  Received  Percent\n";
    for (int i = 0; i < N; i++) {
        cout << setw(2) << (i + 1) << "  " << codes[i] << "  " << setw(3) << mb[i] << "  " << setw(9) << dem[i] << "  " << setw(8) << got[i]
             << "  " << (got[i] * 100 / dem[i]) << "%\n";
    }
    cout << "Delivered " << delivered << " litres, cut off " << cut << ", water left " << left << " litres\n";
    cout << "P6 SIGNATURE = " << sig << "\n";
}

// Runs Part 6 for an ID. Output: the P6 signature.
long long runReport(long long id, bool show) {
    int prm[13];
    makeParams(id, prm);
    int N = prm[0], R = prm[5], C = prm[6], nb, sz[MAXN], lr[MAXN], lc[MAXN], cut;
    char tp[MAXN], codes[MAXN][7], bmap[MAXR][MAXC], rep[1600], mb[MAXN];
    long long dem[MAXN], D, water[MAXB], got[MAXN], delivered, left;
    makePeople(id, N, tp, sz, codes, lr, lc, dem, D);
    runMapFull(id, false, bmap, water, nb);
    int len = buildReport(id, R, C, bmap, rep);
    int sms = (len + 159) / 160;
    long long hv = hashText(rep, len);
    bool ok = roundTrip(rep, R, C, bmap);
    basinSupply(N, R, C, bmap, water, nb, lr, lc, dem, mb, got, delivered, cut, left);
    long long S = 0;
    addSig(S, len); addSig(S, sms); addSig(S, hv);
    for (int i = 0; i < N; i++) { addSig(S, (int)mb[i]); addSig(S, got[i]); }
    addSig(S, delivered);
    addSig(S, left);
    if (show) printReport(rep, len, sms, hv, ok, N, codes, mb, dem, got, delivered, cut, left, S);
    return S;
}

// ===================== text tools (no library string functions) =====================

// Length of a text.
int textLength(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// Changes every small letter to a capital letter.
void toUpperText(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = (char)(s[i] - 32);
    }
}

// Compares two texts like strcmp: negative, zero or positive.
int textCompare(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return a[i] - b[i];
}

// Tells if two texts are equal.
bool textEqual(const char a[], const char b[]) {
    return textCompare(a, b) == 0;
}

// Copies text src into dst (at most maxLen characters).
void textCopy(char dst[], const char src[], int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

// Removes the end-of-line character '\r' (Windows files) from the end of a line.
void trimLine(char line[]) {
    int n = textLength(line);
    while (n > 0 && (line[n - 1] == '\r' || line[n - 1] == ' ')) { line[n - 1] = '\0'; n--; }
}

// Splits a line into words. Output: w. Returns the number of words.
int splitWords(const char line[], char w[][30], int maxW) {
    int cnt = 0, i = 0;
    while (line[i] != '\0' && cnt < maxW) {
        while (line[i] == ' ' || line[i] == '\t') i++;
        if (line[i] == '\0') break;
        int k = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
            if (k < 29) { w[cnt][k] = line[i]; k++; }
            i++;
        }
        w[cnt][k] = '\0';
        cnt++;
    }
    return cnt;
}

// Turns a text into a number. Returns false if a character is not a digit or there are more than 9 digits.
bool textToNumber(const char s[], long long& v) {
    int n = textLength(s);
    if (n == 0 || n > 9) return false;
    v = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        v = v * 10 + (s[i] - '0');
    }
    return true;
}

// ===================== commands =====================

// Gives the command number for a capital-letter word (0 = unknown).
int commandNumber(const char w[]) {
    const char names[15][10] = {"ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES", "REPORT", "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"};
    for (int i = 0; i < 15; i++) {
        if (textEqual(w, names[i])) return i + 1;
    }
    return 0;
}

// Runs part k (0 to 6) for an ID. Returns its signature.
long long runPart(int k, long long id, bool show) {
    switch (k) {
        case 0: return runParams(id, show);
        case 1: return runPeople(id, show);
        case 2: return runShare(id, show);
        case 3: return runTanker(id, show);
        case 4: return runMap(id, show);
        case 5: return runPipes(id, show);
        default: return runReport(id, show);
    }
}

// Prints the signatures P0 to P6 and FINAL for an ID.
void printSignatures(long long id) {
    long long fin = 0;
    for (int k = 0; k < 7; k++) {
        long long s = runPart(k, id, false);
        cout << "P" << k << " SIGNATURE = " << s << "\n";
        addSig(fin, s);
    }
    cout << "FINAL = " << fin << "\n";
}

// Prints the list of commands.
void printHelp() {
    cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT, FIND code,\n";
    cout << "          TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT\n";
}

// Reads a whole number from word w[1] (and w[2] if two). Prints an error and returns false if wrong.
bool readNumbers(char w[][30], int nw, int need, long long vals[]) {
    if (nw < need + 1) { cout << "ERROR: missing value\n"; return false; }
    for (int i = 0; i < need; i++) {
        if (!textToNumber(w[i + 1], vals[i])) { cout << "ERROR: bad number\n"; return false; }
    }
    return true;
}

// Command ID n: sets the ID and prints Part 0.
void cmdId(char w[][30], int nw, bool& hasId, long long& id) {
    long long v[1];
    if (!readNumbers(w, nw, 1, v)) return;
    if (v[0] > 999999) { cout << "ERROR: ID must be from 0 to 999999\n"; return; }
    id = v[0];
    hasId = true;
    runPart(0, id, true);
}

// Command FIND code: looks for a mohalla code with binary search on the sorted codes.
void cmdFind(char w[][30], int nw, long long id) {
    if (nw < 2) { cout << "ERROR: missing value\n"; return; }
    int prm[13];
    makeParams(id, prm);
    int N = prm[0], sz[MAXN], lr[MAXN], lc[MAXN], ord[MAXN];
    char tp[MAXN], codes[MAXN][7], target[30];
    long long dem[MAXN], D;
    makePeople(id, N, tp, sz, codes, lr, lc, dem, D);
    textCopy(target, w[1], 30);
    toUpperText(target);
    for (int i = 0; i < N; i++) {
        int j = i - 1;
        while (j >= 0 && textCompare(codes[ord[j]], codes[i]) > 0) { ord[j + 1] = ord[j]; j--; }
        ord[j + 1] = i;
    }
    int lo = 0, hi = N - 1, comps = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2, cmp = textCompare(target, codes[ord[mid]]);
        comps++;
        if (cmp == 0) {
            int i = ord[mid];
            cout << "Found " << codes[i] << ": mohalla " << (i + 1) << ", type " << tp[i] << ", size " << sz[i] << ", demand " << dem[i]
                 << ", location (" << lr[i] << ", " << lc[i] << ") with " << comps << " comparisons\n";
            return;
        }
        if (cmp < 0) hi = mid - 1;
        else lo = mid + 1;
    }
    cout << "Code " << target << " not found (" << comps << " comparisons)\n";
}

// Reads r lines of c heights each. Prints an error and returns false if something is wrong.
bool readHeights(int r, int c, int h[][MAXC]) {
    char line[101], w[MAXW][30];
    for (int i = 0; i < r; i++) {
        if (!cin.getline(line, 101)) { cout << "ERROR: missing value\n"; return false; }
        int nw = splitWords(line, w, MAXW);
        if (nw < c) { cout << "ERROR: missing value\n"; return false; }
        for (int j = 0; j < c; j++) {
            long long v;
            if (!textToNumber(w[j], v)) { cout << "ERROR: bad number\n"; return false; }
            h[i][j] = (int)v;
        }
    }
    return true;
}

// Command TESTMAP r c: tests the map rules on your own small map (no wells, rocks or rain).
void cmdTestMap(char w[][30], int nw, long long id) {
    long long v[2];
    if (!readNumbers(w, nw, 2, v)) return;
    if (v[0] < 1 || v[0] > MAXR || v[1] < 1 || v[1] > MAXC) { cout << "ERROR: bad number\n"; return; }
    int prm[13];
    makeParams(id, prm);
    int R = (int)v[0], C = (int)v[1], h[MAXR][MAXC], rain[MAXR][MAXC], bR[MAXB], bC[MAXB], cells[MAXB], nb;
    char feat[MAXR][MAXC], bmap[MAXR][MAXC];
    long long water[MAXB], callsM, callsP;
    if (!readHeights(R, C, h)) return;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) { feat[r][c] = '.'; rain[r][c] = 0; }
    }
    analyzeMap(R, C, prm[8], h, feat, rain, bmap, nb, bR, bC, cells, water, callsM, callsP);
    printFlow(R, C, prm[8], h, feat);
    printBasinMap(R, C, bmap);
    printBasinTable(nb, bR, bC, h, feat, cells, water, callsM, callsP);
}

// Command TESTPIPES n m: reads m pipes like "A B" and counts the pipe plans in both ways.
void cmdTestPipes(char w[][30], int nw) {
    long long v[2];
    if (!readNumbers(w, nw, 2, v)) return;
    if (v[0] < 1 || v[0] > MAXNR || v[1] < 0 || v[1] > MAXP) { cout << "ERROR: bad number\n"; return; }
    int n = (int)v[0], m = (int)v[1], pu[MAXP], pv[MAXP];
    char line[101], ww[MAXW][30];
    for (int i = 0; i < m; i++) {
        if (!cin.getline(line, 101) || splitWords(line, ww, MAXW) < 2) { cout << "ERROR: missing value\n"; return; }
        toUpperText(ww[0]);
        toUpperText(ww[1]);
        pu[i] = ww[0][0] - 'A';
        pv[i] = ww[1][0] - 'A';
        if (pu[i] < 0 || pu[i] >= n || pv[i] < 0 || pv[i] >= n || pu[i] == pv[i]) { cout << "ERROR: bad number\n"; return; }
    }
    long long dp, dc, gc, gp;
    countPlans(n, m, pu, pv, dp, dc, gc, gp);
    cout << "Plans by determinant: " << dp << " (det calls " << dc << ")\n";
    cout << "Plans by groups: " << gp << " (groups checked " << gc << ")\n";
    cout << "Both methods agree: " << (dp == gp ? "YES" : "NO") << "\n";
}

// Runs one command line. Input: words w, count nw. Changes hasId and id.
void runCommand(char w[][30], int nw, bool& hasId, long long& id) {
    int cmd = commandNumber(w[0]);
    if (cmd == 0) { cout << "ERROR: unknown command\n"; return; }
    if (cmd == 1) { cmdId(w, nw, hasId, id); return; }
    if (cmd == 14) { printHelp(); return; }
    if (!hasId) { cout << "ERROR: give ID first\n"; return; }
    switch (cmd) {
        case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            runPart(cmd - 2, id, true);
            break;
        case 9: cmdFind(w, nw, id); break;
        case 10: cmdTestMap(w, nw, id); break;
        case 11: cmdTestPipes(w, nw); break;
        case 12:
            for (int k = 0; k < 7; k++) runPart(k, id, true);
            printSignatures(id);
            break;
        case 13: printSignatures(id); break;
    }
}

// Reads commands one line at a time until QUIT or the end of the input.
void controlRoom() {
    char line[101], w[MAXW][30];
    bool hasId = false;
    long long id = 0;
    while (cin.getline(line, 101)) {
        trimLine(line);
        int nw = splitWords(line, w, MAXW);
        if (nw == 0) continue;
        cout << ">> " << line << "\n";
        toUpperText(w[0]);
        if (textEqual(w[0], "QUIT")) break;
        runCommand(w, nw, hasId, id);
    }
}

int main() {
    cout << "KAREZ-26 by Manahil, CMS ID 619493\n";
    controlRoom();
    return 0;
}
