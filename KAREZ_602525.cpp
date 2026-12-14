#include <iostream>
#include <iomanip>
using namespace std;
const long long MOD_SIG = 1000000007LL;
const long long MOD_WALK = 1000003LL;
const long long RNG_MULT = 48271LL;
const long long RNG_MOD = 2147483647LL;
const int MAX_N = 25;
const int MAX_M = 20;
const int MAX_R = 25;
const int MAX_C = 30;
const int MAX_NR = 12;
const int MAX_PIPES = 60;
const int MAX_LINE = 101;
const int MAX_RPT = 2000;
long long myAbs(long long x);
long long nextRandom(long long &state);
long long rnd(long long &state, long long lo, long long hi);
void startPart(long long &state, long long id, int p);
void addSig(long long &s, long long x);
int strLen(const char s[]);
void strCopy(char dst[], const char src[]);
void toUpperStr(char s[]);
int strCmp(const char a[], const char b[]);
bool parseNonNegInt(const char s[], long long &val);
int splitWords(const char line[], char words[][MAX_LINE], int maxW);
int typeToNum(char t);
int typeToRate(char t);
void computeParams(long long id, long long params[]);
long long calcP0Sig(const long long params[]);
void printParams(const long long params[], long long p0);
void generateMohallas(long long id, int n, char mType[], int mSize[], char mCode[][7], int mLR[], int mLC[], long long mDem[], long long &totalD);
long long calcP1Sig(int n, const char mType[], const int mSize[], const char mCode[][7], const int mLR[], const int mLC[], const long long mDem[], long long totalD);
void printPeople(int n, const char mType[], const int mSize[], const char mCode[][7], const int mLR[], const int mLC[], const long long mDem[], long long totalD, long long p1);
void sortOrderA(int n, int var, const char mType[], const long long mDem[], int order[]);
void runPolicyA(int n, int var, long long v, const char mType[], const long long mDem[], int order[], long long allocA[]);
void runPolicyB(int n, long long v, long long dTotal, const long long d[], const int ids[], long long allocB[]);
void runPolicyC(int n, long long v, const char mType[], const long long mDem[], long long allocC[]);
void computeMeasures(int n, const long long d[], const long long a[], long long &fullCnt, long long &zeroCnt, long long &minPct, long long &avgPct);
void sortLongAsc(int n, long long arr[]);
void binarySearchCount(int n, const long long sorted[], long long x, int &ans, int &cmps);
void linearSearchCount(int n, const long long sorted[], long long x, int &ans, int &cmps);
long long calcP2Sig(int n, long long v, const long long aA[], const long long aB[], const long long mA[], const long long mB[], const long long xVals[], const int xRes[][3]);
void printShare(int n, long long v, const long long d[], const int order[], const long long aA[], const long long aB[], const long long aC[], const long long mA[], const long long mB[], const long long mC[], const long long xVals[], const int xRes[][3], long long p2);
long long runSharePart(int n, int var, long long pct, long long totalD, const char mType[], const long long mDem[], bool doPrint);
void generateTanker(long long id, int m, long long s[], int p[]);
void solveTanker1(int idx, int m, long long q, long long curL, long long curP, int curTake[], const long long s[], const int p[], long long &bestL, long long &bestP, int bestTake[], long long &calls);
void solveTanker2(int idx, int m, long long q, long long curL, long long curP, int curTake[], const long long s[], const int p[], long long &bestL, long long &bestP, int bestTake[], long long &calls);
void solveTanker3(int idx, int m, long long q, long long curL, long long curP, int curTake[], const long long s[], const int p[], const int sufP[], long long &bestL, long long &bestP, int bestTake[], long long &calls);
long long calcP3Sig(int m, const long long s[], const int p[], const int bestTake[], long long bestP, long long bestL, long long c1, long long c2, long long c3, long long q4, const int smTake[], long long smP, long long smL, long long smC);
void printTanker(int m, const long long s[], const int p[], const int bestTake[], long long bestP, long long bestL, long long c1, long long c2, long long c3, bool sameAns, long long q4, const int smTake[], long long smP, long long smL, long long smC, long long p3);
long long runTankerPart(long long id, int mT, long long qCap, bool doPrint);
void smoothHeights(int r, int c, int sm, long long h[][MAX_C]);
void buildValleyMap(long long id, int r, int c, int sm, int kw, int kb, long long h[][MAX_C], int cellType[][MAX_C], long long rain[][MAX_C]);
void getDirOffsets(int dir, int dr[], int dc[]);
void findBestNeighbor(int r, int c, int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], int &nr, int &nc, char &arrow);
void findSinkMem(int r, int c, int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], int memoR[][MAX_C], int memoC[][MAX_C], int &sr, int &sc, long long &calls);
void findSinkNoMem(int r, int c, int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], int &sr, int &sc, long long &calls);
void sortBasins(int numBasins, int bRow[], int bCol[], long long bHeight[], int bIsWell[]);
void analyzeBasins(int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], const long long rain[][MAX_C], char flowMap[][MAX_C], char basinMap[][MAX_C], int bRow[], int bCol[], long long bHeight[], int bIsWell[], int bCells[], long long bWater[], int &numBasins, long long &cMem, long long &cNoMem);
long long calcP4Sig(int rows, int cols, const long long h[][MAX_C], const char basinMap[][MAX_C], int numBasins, const int bRow[], const int bCol[], const int bCells[], const long long bWater[], long long cMem, long long cNoMem);
void printMapPart(int rows, int cols, const long long h[][MAX_C], const char flowMap[][MAX_C], const char basinMap[][MAX_C], int numBasins, const int bRow[], const int bCol[], const long long bHeight[], const int bIsWell[], const int bCells[], const long long bWater[], long long cMem, long long cNoMem, long long p4, bool isTest);
long long runMapPart(long long id, const long long params[], char basinM[][MAX_C], long long bWater[], int &numBasins, bool doPrint);
void generatePipes(long long id, int nr, int adj[][MAX_NR], int pipeU[], int pipeV[], int &numPipes);
void matMult(int nr, const long long a[][MAX_NR], const long long b[][MAX_NR], long long res[][MAX_NR]);
void matPowerRec(int nr, const long long a[][MAX_NR], int k, long long res[][MAX_NR], long long &mults);
long long detRec(int s, const long long m[][MAX_NR], long long &calls);
void visitGroupRec(int u, int nr, const int gAdj[][MAX_NR], int vis[]);
void searchGroupsRec(int idx, int chosen, int nr, int numPipes, const int pipeU[], const int pipeV[], int gAdj[][MAX_NR], long long &groupsChecked, long long &plansFound);
long long calcP5Sig(int nr, int numPipes, const int pipeU[], const int pipeV[], const long long w[][MAX_NR], long long m1, long long m2, long long pl1, long long dCalls, long long gChk, long long pl2);
void printPipesPart(int nr, int numPipes, const int pipeU[], const int pipeV[], const int adj[][MAX_NR], const long long a2diag[], const long long w[][MAX_NR], long long m1, long long m2, long long pl1, long long dCalls, long long gChk, long long pl2, long long p5);
long long runPipesPart(long long id, int nr, int kWalk, bool doPrint);
bool decodeSmsCheck(int rows, int cols, const char basinMap[][MAX_C], const char report[], int rptLen);
void buildSmsReport(long long id, int rows, int cols, const char basinMap[][MAX_C], char report[], int &rptLen, long long &smsNeeded, long long &rptHash, bool &roundOk);
void computeBasinSupply(int n, int rows, int cols, int numBasins, const char basinMap[][MAX_C], const long long bWater[], const int mLR[], const int mLC[], const long long mDem[], char mBasin[], long long mGot[], long long &deliv, int &cutOff, long long &wLeft);
long long calcP6Sig(int n, int rptLen, long long smsNeeded, long long rptHash, const char mBasin[], const long long mGot[], long long deliv, long long wLeft);
void printReportPart(int n, const char mCode[][7], const char mBasin[], const long long mDem[], const long long mGot[], int rptLen, long long smsNeeded, long long rptHash, bool roundOk, const char report[], long long deliv, int cutOff, long long wLeft, long long p6);
long long runReportPart(long long id, const long long params[], int numBasins, const char basinM[][MAX_C], const long long bWater[], const char mCode[][7], const int mLR[], const int mLC[], const long long mDem[], bool doPrint);
void findMohallaByCode(int n, const char mCode[][7], const char mType[], const int mSize[], const long long mDem[], const int mLR[], const int mLC[], const char query[]);
void runTestMap(int r, int c, int dir);
void runTestPipes(int nr, int m);
void dispatchCommand(int cmdId, const char words[][MAX_LINE], int wCnt, bool &hasId, long long &curId, bool &running);
// Gets absolute value of x. Input: x. Output: |x|.
long long myAbs(long long x) { return (x < 0) ? -x : x; }
// Advances RNG state and returns next value. Input/Output: state.
long long nextRandom(long long &state) {
    state = (state * RNG_MULT) % RNG_MOD;
    return state;
}
// Returns random integer in [lo, hi]. Input: state, lo, hi. Output: random value.
long long rnd(long long &state, long long lo, long long hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}
// Initializes seed for part p and runs 10 warm-up steps. Input: id, p. Output: state.
void startPart(long long &state, long long id, int p) {
    state = id * 10 + p;
    for (int i = 0; i < 10; i++) nextRandom(state);
}
// Adds x into rolling signature s. Input: x. Output: updated s.
void addSig(long long &s, long long x) { s = (s * 31 + x) % MOD_SIG; }
// Returns length of C-string s. Input: s. Output: length.
int strLen(const char s[]) {
    int len = 0;
    while (s[len] != '\0') len++;
    return len;
}
// Copies src string into dst. Input: src. Output: dst.
void strCopy(char dst[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}
// Uppercases lowercase letters in s. Input/Output: s.
void toUpperStr(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = (char)(s[i] - 'a' + 'A');
    }
}
// Compares strings a and b. Input: a, b. Output: diff (<0, 0, >0).
int strCmp(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return (int)a[i] - (int)b[i];
        i++;
    }
    return (int)a[i] - (int)b[i];
}
// Parses up to 9 digits into non-negative int. Input: s. Output: val, valid flag.
bool parseNonNegInt(const char s[], long long &val) {
    int len = strLen(s);
    if (len == 0 || len > 9) return false;
    long long res = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        res = res * 10 + (s[i] - '0');
    }
    val = res;
    return true;
}
// Splits line by spaces/tabs into words. Input: line, maxW. Output: words, count.
int splitWords(const char line[], char words[][MAX_LINE], int maxW) {
    int i = 0, cnt = 0;
    while (line[i] != '\0' && cnt < maxW) {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') i++;
        if (line[i] == '\0') break;
        int j = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            words[cnt][j++] = line[i++];
        }
        words[cnt][j] = '\0';
        cnt++;
    }
    return cnt;
}
// Converts mohalla type char to 1..4. Input: t. Output: type code.
int typeToNum(char t) {
    if (t == 'H') return 1;
    if (t == 'S') return 2;
    if (t == 'R') return 3;
    return 4;
}
// Returns daily litres per unit for mohalla type t. Input: t. Output: rate.
int typeToRate(char t) {
    if (t == 'H') return 120;
    if (t == 'S') return 20;
    if (t == 'R') return 75;
    return 3000;
}
// Computes 13 Part 0 parameters from id. Input: id. Output: params[0..12].
void computeParams(long long id, long long params[]) {
    params[0] = 12 + id % 7;
    params[1] = 40 + id % 31;
    params[2] = id % 2;
    params[3] = 10 + id % 6;
    params[4] = 12000 + 500 * (id % 13);
    params[5] = 12 + id % 5;
    params[6] = 16 + (id / 10) % 7;
    params[7] = 5 + (id / 100) % 3;
    params[8] = id % 8;
    params[9] = 2 + (id / 1000) % 3;
    params[10] = 3 + (id / 10000) % 4;
    params[11] = 6 + (id / 7) % 3;
    params[12] = 20 + id % 11;
}
// Computes P0 signature from params. Input: params. Output: P0 signature.
long long calcP0Sig(const long long params[]) {
    long long s = 0;
    for (int i = 0; i < 13; i++) addSig(s, params[i]);
    return s;
}
// Prints Part 0 parameters and P0. Input: params, p0. Output: console.
void printParams(const long long params[], long long p0) {
    const char names[13][5] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};
    cout << "--- PART 0: PERSONAL PARAMETERS ---\n";
    for (int i = 0; i < 13; i++) cout << setw(4) << names[i] << " = " << params[i] << "\n";
    cout << "P0 SIGNATURE = " << p0 << "\n";
}
// Generates N mohallas with unique codes. Input: id, n. Output: mohalla arrays, totalD.
void generateMohallas(long long id, int n, char mType[], int mSize[], char mCode[][7], int mLR[], int mLC[], long long mDem[], long long &totalD) {
    long long st = 0;
    startPart(st, id, 1);
    totalD = 0;
    for (int i = 0; i < n; i++) {
        int t = (int)rnd(st, 1, 100), lo = 300, hi = 6000;
        if (t <= 8) { mType[i] = 'H'; lo = 50; hi = 400; }
        else if (t <= 20) { mType[i] = 'S'; lo = 200; hi = 1500; }
        else if (t <= 40) { mType[i] = 'F'; lo = 5; hi = 60; }
        else { mType[i] = 'R'; lo = 300; hi = 6000; }
        mSize[i] = (int)rnd(st, lo, hi);
        bool dup = true;
        while (dup) {
            mCode[i][0] = (char)('A' + rnd(st, 0, 25));
            mCode[i][1] = (char)('A' + rnd(st, 0, 25));
            mCode[i][2] = '-';
            int num = (int)rnd(st, 100, 999);
            mCode[i][3] = (char)('0' + num / 100);
            mCode[i][4] = (char)('0' + (num / 10) % 10);
            mCode[i][5] = (char)('0' + num % 10);
            mCode[i][6] = '\0';
            dup = false;
            for (int j = 0; j < i; j++) if (strCmp(mCode[i], mCode[j]) == 0) { dup = true; break; }
        }
        mLR[i] = (int)rnd(st, 0, 99);
        mLC[i] = (int)rnd(st, 0, 99);
        mDem[i] = (long long)mSize[i] * typeToRate(mType[i]);
        totalD += mDem[i];
    }
}
// Computes P1 signature for mohallas and totalD. Input: mohalla data, totalD. Output: P1.
long long calcP1Sig(int n, const char mType[], const int mSize[], const char mCode[][7], const int mLR[], const int mLC[], const long long mDem[], long long totalD) {
    long long s = 0;
    for (int i = 0; i < n; i++) {
        addSig(s, typeToNum(mType[i]));
        addSig(s, mSize[i]);
        for (int k = 0; k < 6; k++) addSig(s, (long long)mCode[i][k]);
        addSig(s, mLR[i]);
        addSig(s, mLC[i]);
        addSig(s, mDem[i]);
    }
    addSig(s, totalD);
    return s;
}
// Prints Part 1 table, type counts, totalD, and P1. Input: mohalla data, totalD, p1. Output: console.
void printPeople(int n, const char mType[], const int mSize[], const char mCode[][7], const int mLR[], const int mLC[], const long long mDem[], long long totalD, long long p1) {
    const char orderT[4] = {'H', 'S', 'R', 'F'};
    cout << "--- PART 1: PEOPLE OF THE VALLEY ---\n";
    cout << "No  Code    Type   Size     Demand      Location\n";
    for (int i = 0; i < n; i++) {
        cout << setw(2) << (i + 1) << "  " << mCode[i] << "  " << mType[i] << "     "
             << setw(5) << mSize[i] << "  " << setw(9) << mDem[i] << "  (" << mLR[i] << ", " << mLC[i] << ")\n";
    }
    for (int k = 0; k < 4; k++) {
        int cnt = 0; long long sum = 0;
        for (int i = 0; i < n; i++) if (mType[i] == orderT[k]) { cnt++; sum += mDem[i]; }
        cout << "Type " << orderT[k] << ": " << cnt << " mohallas, demand = " << sum << "\n";
    }
    cout << "Total demand D = " << totalD << "\nP1 SIGNATURE = " << p1 << "\n";
}
// Sorts indices into Policy A serving order. Input: n, var, mType, mDem. Output: order.
void sortOrderA(int n, int var, const char mType[], const long long mDem[], int order[]) {
    for (int i = 0; i < n; i++) order[i] = i;
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            int u = order[j], w = order[best];
            int tu = typeToNum(mType[u]), tw = typeToNum(mType[w]);
            bool takeU = false;
            if (tu != tw) takeU = (tu < tw);
            else if (mDem[u] != mDem[w]) takeU = (var == 0) ? (mDem[u] < mDem[w]) : (mDem[u] > mDem[w]);
            else takeU = (u < w);
            if (takeU) best = j;
        }
        int tmp = order[i]; order[i] = order[best]; order[best] = tmp;
    }
}
// Allocates water using Policy A. Input: n, var, v, mType, mDem. Output: order, allocA.
void runPolicyA(int n, int var, long long v, const char mType[], const long long mDem[], int order[], long long allocA[]) {
    sortOrderA(n, var, mType, mDem, order);
    long long rem = v;
    for (int i = 0; i < n; i++) {
        int idx = order[i];
        if (rem >= mDem[idx]) { allocA[idx] = mDem[idx]; rem -= mDem[idx]; }
        else { allocA[idx] = rem; rem = 0; }
    }
}
// Allocates water by largest remainder (Policy B). Input: n, v, dTotal, d, ids. Output: allocB.
void runPolicyB(int n, long long v, long long dTotal, const long long d[], const int ids[], long long allocB[]) {
    long long rem[MAX_N], sumBase = 0;
    int used[MAX_N];
    for (int i = 0; i < n; i++) {
        allocB[i] = (dTotal > 0) ? (v * d[i] / dTotal) : 0;
        rem[i] = (dTotal > 0) ? (v * d[i] % dTotal) : 0;
        sumBase += allocB[i];
        used[i] = 0;
    }
    long long left = v - sumBase;
    for (long long k = 0; k < left; k++) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (used[i] || allocB[i] >= d[i]) continue;
            if (best == -1 || rem[i] > rem[best] || (rem[i] == rem[best] && ids[i] < ids[best])) best = i;
        }
        if (best != -1) { allocB[best]++; used[best] = 1; }
    }
}
// Allocates water with Policy C (Hospitals first, rest via Policy B). Input: n, v, mType, mDem. Output: allocC.
void runPolicyC(int n, long long v, const char mType[], const long long mDem[], long long allocC[]) {
    long long hDem[MAX_N], oDem[MAX_N], hAlloc[MAX_N], oAlloc[MAX_N], hTot = 0, oTot = 0;
    int hIds[MAX_N], oIds[MAX_N], hCnt = 0, oCnt = 0;
    for (int i = 0; i < n; i++) {
        allocC[i] = 0;
        if (mType[i] == 'H') { hIds[hCnt] = i; hDem[hCnt++] = mDem[i]; hTot += mDem[i]; }
        else { oIds[oCnt] = i; oDem[oCnt++] = mDem[i]; oTot += mDem[i]; }
    }
    if (hTot >= v) {
        runPolicyB(hCnt, v, hTot, hDem, hIds, hAlloc);
        for (int i = 0; i < hCnt; i++) allocC[hIds[i]] = hAlloc[i];
        return;
    }
    for (int i = 0; i < hCnt; i++) allocC[hIds[i]] = hDem[i];
    if (oCnt > 0) {
        runPolicyB(oCnt, v - hTot, oTot, oDem, oIds, oAlloc);
        for (int i = 0; i < oCnt; i++) allocC[oIds[i]] = oAlloc[i];
    }
}
// Computes FULL, ZERO, MIN%, and AVG%. Input: n, d, a. Output: measures.
void computeMeasures(int n, const long long d[], const long long a[], long long &fullCnt, long long &zeroCnt, long long &minPct, long long &avgPct) {
    fullCnt = 0; zeroCnt = 0; minPct = 100;
    long long sumPct = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] == d[i]) fullCnt++;
        if (a[i] == 0) zeroCnt++;
        long long pct = a[i] * 100 / d[i];
        if (pct < minPct) minPct = pct;
        sumPct += pct;
    }
    avgPct = sumPct / n;
}
// Sorts long long array ascending. Input: n. Output: sorted arr.
void sortLongAsc(int n, long long arr[]) {
    for (int i = 1; i < n; i++) {
        long long key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) { arr[j + 1] = arr[j]; j--; }
        arr[j + 1] = key;
    }
}
// Counts items <= x with binary search. Input: n, sorted, x. Output: ans, cmps.
void binarySearchCount(int n, const long long sorted[], long long x, int &ans, int &cmps) {
    int lo = 0, hi = n;
    cmps = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        cmps++;
        if (sorted[mid] <= x) lo = mid + 1;
        else hi = mid;
    }
    ans = lo;
}
// Counts items <= x with linear search. Input: n, sorted, x. Output: ans, cmps.
void linearSearchCount(int n, const long long sorted[], long long x, int &ans, int &cmps) {
    int pos = 0;
    cmps = 0;
    while (pos < n) {
        cmps++;
        if (sorted[pos] > x) break;
        else pos++;
    }
    ans = pos;
}
// Computes P2 signature. Input: Part 2 data. Output: P2.
long long calcP2Sig(int n, long long v, const long long aA[], const long long aB[], const long long mA[], const long long mB[], const long long xVals[], const int xRes[][3]) {
    long long s = 0;
    addSig(s, v);
    for (int i = 0; i < n; i++) addSig(s, aA[i]);
    for (int i = 0; i < n; i++) addSig(s, aB[i]);
    for (int k = 0; k < 4; k++) addSig(s, mA[k]);
    for (int k = 0; k < 4; k++) addSig(s, mB[k]);
    for (int j = 0; j < 3; j++) {
        addSig(s, xVals[j]); addSig(s, xRes[j][0]);
        addSig(s, xRes[j][1]); addSig(s, xRes[j][2]);
    }
    return s;
}
// Prints Part 2 allocations, measures, searches, and P2. Input: Part 2 data. Output: console.
void printShare(int n, long long v, const long long d[], const int order[], const long long aA[], const long long aB[], const long long aC[], const long long mA[], const long long mB[], const long long mC[], const long long xVals[], const int xRes[][3], long long p2) {
    cout << "--- PART 2: SHARING THE WATER FAIRLY ---\nAvailable V = " << v << " litres\nPolicy A order:";
    for (int i = 0; i < n; i++) cout << " " << (order[i] + 1);
    cout << "\nNo   Demand    Policy A    Policy B    Policy C\n";
    for (int i = 0; i < n; i++) {
        cout << setw(2) << (i + 1) << "  " << setw(7) << d[i] << "  " << setw(10) << aA[i]
             << "  " << setw(10) << aB[i] << "  " << setw(10) << aC[i] << "\n";
    }
    cout << "Measures A: FULL=" << mA[0] << " ZERO=" << mA[1] << " MIN%=" << mA[2] << " AVG%=" << mA[3] << "\n";
    cout << "Measures B: FULL=" << mB[0] << " ZERO=" << mB[1] << " MIN%=" << mB[2] << " AVG%=" << mB[3] << "\n";
    cout << "Measures C: FULL=" << mC[0] << " ZERO=" << mC[1] << " MIN%=" << mC[2] << " AVG%=" << mC[3] << "\n";
    for (int j = 0; j < 3; j++) {
        cout << "X=" << xVals[j] << ": ans=" << xRes[j][0] << ", binary=" << xRes[j][1] << " cmps, linear=" << xRes[j][2] << " cmps\n";
    }
    cout << "P2 SIGNATURE = " << p2 << "\n";
}
// Runs Part 2 logic and returns P2. Input: n, var, pct, totalD, mType, mDem, doPrint. Output: P2.
long long runSharePart(int n, int var, long long pct, long long totalD, const char mType[], const long long mDem[], bool doPrint) {
    int order[MAX_N], allIds[MAX_N], xRes[3][3];
    long long v = totalD * pct / 100, aA[MAX_N], aB[MAX_N], aC[MAX_N], sortedD[MAX_N];
    long long mA[4], mB[4], mC[4], xVals[3] = {v / n, 50000, 250000};
    for (int i = 0; i < n; i++) { allIds[i] = i; sortedD[i] = mDem[i]; }
    runPolicyA(n, var, v, mType, mDem, order, aA);
    runPolicyB(n, v, totalD, mDem, allIds, aB);
    runPolicyC(n, v, mType, mDem, aC);
    computeMeasures(n, mDem, aA, mA[0], mA[1], mA[2], mA[3]);
    computeMeasures(n, mDem, aB, mB[0], mB[1], mB[2], mB[3]);
    computeMeasures(n, mDem, aC, mC[0], mC[1], mC[2], mC[3]);
    sortLongAsc(n, sortedD);
    for (int j = 0; j < 3; j++) {
        binarySearchCount(n, sortedD, xVals[j], xRes[j][0], xRes[j][1]);
        linearSearchCount(n, sortedD, xVals[j], xRes[j][0], xRes[j][2]);
    }
    long long p2 = calcP2Sig(n, v, aA, aB, mA, mB, xVals, xRes);
    if (doPrint) printShare(n, v, mDem, order, aA, aB, aC, mA, mB, mC, xVals, xRes, p2);
    return p2;
}
// Generates tanker request sizes and priorities. Input: id, m. Output: s, p.
void generateTanker(long long id, int m, long long s[], int p[]) {
    long long st = 0;
    startPart(st, id, 3);
    for (int i = 0; i < m; i++) { s[i] = rnd(st, 10, 90) * 100; p[i] = (int)rnd(st, 1, 9); }
}
// Version 1 recursive search (no pruning). Input: state & arrays. Output: bestL, bestP, bestTake, calls.
void solveTanker1(int idx, int m, long long q, long long curL, long long curP, int curTake[], const long long s[], const int p[], long long &bestL, long long &bestP, int bestTake[], long long &calls) {
    calls++;
    if (idx == m) {
        if (curL <= q && (curP > bestP || (curP == bestP && curL < bestL))) {
            bestP = curP; bestL = curL;
            for (int i = 0; i < m; i++) bestTake[i] = curTake[i];
        }
        return;
    }
    curTake[idx] = 1;
    solveTanker1(idx + 1, m, q, curL + s[idx], curP + p[idx], curTake, s, p, bestL, bestP, bestTake, calls);
    curTake[idx] = 0;
    solveTanker1(idx + 1, m, q, curL, curP, curTake, s, p, bestL, bestP, bestTake, calls);
}
// Version 2 recursive search (skips TAKE if over capacity). Input: state & arrays. Output: bestL, bestP, bestTake, calls.
void solveTanker2(int idx, int m, long long q, long long curL, long long curP, int curTake[], const long long s[], const int p[], long long &bestL, long long &bestP, int bestTake[], long long &calls) {
    calls++;
    if (idx == m) {
        if (curP > bestP || (curP == bestP && curL < bestL)) {
            bestP = curP; bestL = curL;
            for (int i = 0; i < m; i++) bestTake[i] = curTake[i];
        }
        return;
    }
    if (curL + s[idx] <= q) {
        curTake[idx] = 1;
        solveTanker2(idx + 1, m, q, curL + s[idx], curP + p[idx], curTake, s, p, bestL, bestP, bestTake, calls);
    }
    curTake[idx] = 0;
    solveTanker2(idx + 1, m, q, curL, curP, curTake, s, p, bestL, bestP, bestTake, calls);
}
// Version 3 recursive search (prunes by suffix priority bound). Input: state, sufP. Output: bestL, bestP, bestTake, calls.
void solveTanker3(int idx, int m, long long q, long long curL, long long curP, int curTake[], const long long s[], const int p[], const int sufP[], long long &bestL, long long &bestP, int bestTake[], long long &calls) {
    calls++;
    if (curP + sufP[idx] < bestP) return;
    if (idx == m) {
        if (curP > bestP || (curP == bestP && curL < bestL)) {
            bestP = curP; bestL = curL;
            for (int i = 0; i < m; i++) bestTake[i] = curTake[i];
        }
        return;
    }
    if (curL + s[idx] <= q) {
        curTake[idx] = 1;
        solveTanker3(idx + 1, m, q, curL + s[idx], curP + p[idx], curTake, s, p, sufP, bestL, bestP, bestTake, calls);
    }
    curTake[idx] = 0;
    solveTanker3(idx + 1, m, q, curL, curP, curTake, s, p, sufP, bestL, bestP, bestTake, calls);
}
// Computes P3 signature. Input: tanker results & small test. Output: P3.
long long calcP3Sig(int m, const long long s[], const int p[], const int bestTake[], long long bestP, long long bestL, long long c1, long long c2, long long c3, long long q4, const int smTake[], long long smP, long long smL, long long smC) {
    long long sig = 0;
    for (int i = 0; i < m; i++) { addSig(sig, s[i]); addSig(sig, p[i]); }
    for (int i = 0; i < m; i++) { if (bestTake[i]) addSig(sig, i + 1); }
    addSig(sig, bestP); addSig(sig, bestL);
    addSig(sig, c1); addSig(sig, c2); addSig(sig, c3);
    addSig(sig, q4);
    for (int i = 0; i < 4; i++) { if (smTake[i]) addSig(sig, i + 1); }
    addSig(sig, smP); addSig(sig, smL); addSig(sig, smC);
    return sig;
}
// Prints Part 3 requests, best selection, calls, and P3. Input: Part 3 data. Output: console.
void printTanker(int m, const long long s[], const int p[], const int bestTake[], long long bestP, long long bestL, long long c1, long long c2, long long c3, bool sameAns, long long q4, const int smTake[], long long smP, long long smL, long long smC, long long p3) {
    cout << "--- PART 3: THE EMERGENCY TANKER ---\n";
    for (int i = 0; i < m; i++) cout << "Request " << (i + 1) << ": " << s[i] << " L, priority " << p[i] << "\n";
    cout << "Best group:";
    for (int i = 0; i < m; i++) if (bestTake[i]) cout << " " << (i + 1);
    cout << " (" << bestL << " litres, priority " << bestP << ")\n";
    cout << "Calls: V1=" << c1 << ", V2=" << c2 << ", V3=" << c3 << "\n";
    cout << "SAME ANSWER IN ALL VERSIONS: " << (sameAns ? "YES" : "NO") << "\n";
    cout << "Small test Q4=" << q4 << ", best group:";
    for (int i = 0; i < 4; i++) if (smTake[i]) cout << " " << (i + 1);
    cout << " (" << smL << " litres, priority " << smP << "), " << smC << " calls\n";
    cout << "P3 SIGNATURE = " << p3 << "\n";
}
// Runs Part 3 versions and returns P3. Input: id, mT, qCap, doPrint. Output: P3.
long long runTankerPart(long long id, int mT, long long qCap, bool doPrint) {
    int pReq[MAX_M], sufP[MAX_M + 1], curTk[MAX_M], bt1[MAX_M], bt2[MAX_M], bt3[MAX_M], smTk[MAX_M];
    long long sReq[MAX_M], bL1 = 0, bP1 = 0, c1 = 0, bL2 = 0, bP2 = 0, c2 = 0, bL3 = 0, bP3 = 0, c3 = 0, smL = 0, smP = 0, smC = 0;
    generateTanker(id, mT, sReq, pReq);
    sufP[mT] = 0;
    for (int i = mT - 1; i >= 0; i--) sufP[i] = sufP[i + 1] + pReq[i];
    for (int i = 0; i < mT; i++) { curTk[i] = 0; bt1[i] = 0; bt2[i] = 0; bt3[i] = 0; smTk[i] = 0; }
    solveTanker1(0, mT, qCap, 0, 0, curTk, sReq, pReq, bL1, bP1, bt1, c1);
    solveTanker2(0, mT, qCap, 0, 0, curTk, sReq, pReq, bL2, bP2, bt2, c2);
    solveTanker3(0, mT, qCap, 0, 0, curTk, sReq, pReq, sufP, bL3, bP3, bt3, c3);
    long long q4 = (sReq[0] + sReq[1] + sReq[2] + sReq[3]) / 2;
    solveTanker2(0, 4, q4, 0, 0, curTk, sReq, pReq, smL, smP, smTk, smC);
    bool sameAns = (bP1 == bP2 && bP2 == bP3 && bL1 == bL2 && bL2 == bL3);
    long long p3 = calcP3Sig(mT, sReq, pReq, bt2, bP2, bL2, c1, c2, c3, q4, smTk, smP, smL, smC);
    if (doPrint) printTanker(mT, sReq, pReq, bt2, bP2, bL2, c1, c2, c3, sameAns, q4, smTk, smP, smL, smC, p3);
    return p3;
}
// Smooths heights sm rounds using temp grid. Input: r, c, sm. Output: h.
void smoothHeights(int r, int c, int sm, long long h[][MAX_C]) {
    long long tmp[MAX_R][MAX_C];
    for (int rndIdx = 0; rndIdx < sm; rndIdx++) {
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                long long sum = h[i][j]; int cnt = 1;
                if (i > 0) { sum += h[i - 1][j]; cnt++; }
                if (j + 1 < c) { sum += h[i][j + 1]; cnt++; }
                if (i + 1 < r) { sum += h[i + 1][j]; cnt++; }
                if (j > 0) { sum += h[i][j - 1]; cnt++; }
                tmp[i][j] = sum / cnt;
            }
        }
        for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) h[i][j] = tmp[i][j];
    }
}
// Builds height map, wells, rocks, and storm rain. Input: id, r, c, sm, kw, kb. Output: h, cellType, rain.
void buildValleyMap(long long id, int r, int c, int sm, int kw, int kb, long long h[][MAX_C], int cellType[][MAX_C], long long rain[][MAX_C]) {
    long long st = 0;
    startPart(st, id, 4);
    for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) { h[i][j] = rnd(st, 0, 499); cellType[i][j] = 0; }
    smoothHeights(r, c, sm, h);
    int cr = (int)rnd(st, 0, r - 1), cc = (int)rnd(st, 0, c - 1);
    for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
    for (int k = 0; k < kw; k++) {
        int wr = (int)rnd(st, 0, r - 1), wc = (int)rnd(st, 0, c - 1);
        while (cellType[wr][wc] != 0) { wr = (int)rnd(st, 0, r - 1); wc = (int)rnd(st, 0, c - 1); }
        cellType[wr][wc] = 1;
    }
    for (int k = 0; k < kb; k++) {
        int br = (int)rnd(st, 0, r - 1), bc = (int)rnd(st, 0, c - 1);
        while (cellType[br][bc] != 0) { br = (int)rnd(st, 0, r - 1); bc = (int)rnd(st, 0, c - 1); }
        cellType[br][bc] = 2;
    }
    int sr = (int)rnd(st, 0, r - 1), sc = (int)rnd(st, 0, c - 1);
    long long pRain = rnd(st, 60, 120);
    for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) {
        long long val = pRain - 6 * (myAbs(i - sr) + myAbs(j - sc));
        rain[i][j] = (val < 0 || cellType[i][j] == 2) ? 0 : val;
    }
}
// Fills row/col deltas for direction mode dir (0..7). Input: dir. Output: dr, dc.
void getDirOffsets(int dir, int dr[], int dc[]) {
    const int table[8][4] = {
        {0, 1, 2, 3}, {1, 2, 3, 0}, {2, 3, 0, 1}, {3, 0, 1, 2},
        {0, 3, 2, 1}, {3, 2, 1, 0}, {2, 1, 0, 3}, {1, 0, 3, 2}
    };
    const int baseR[4] = {-1, 0, 1, 0}, baseC[4] = {0, 1, 0, -1};
    for (int k = 0; k < 4; k++) { dr[k] = baseR[table[dir][k]]; dc[k] = baseC[table[dir][k]]; }
}
// Finds lowest non-rock neighbor in direction order. Input: r, c, rows, cols, dir, h, cellType. Output: nr, nc, arrow.
void findBestNeighbor(int r, int c, int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], int &nr, int &nc, char &arrow) {
    nr = r; nc = c; arrow = 'o';
    if (cellType[r][c] == 1) { arrow = 'W'; return; }
    if (cellType[r][c] == 2) { arrow = '#'; return; }
    int dr[4], dc[4];
    getDirOffsets(dir, dr, dc);
    long long bestH = h[r][c];
    for (int k = 0; k < 4; k++) {
        int rr = r + dr[k], cc = c + dc[k];
        if (rr >= 0 && rr < rows && cc >= 0 && cc < cols && cellType[rr][cc] != 2 && h[rr][cc] < bestH) {
            bestH = h[rr][cc]; nr = rr; nc = cc;
            arrow = (dr[k] == -1) ? '^' : ((dc[k] == 1) ? '>' : ((dr[k] == 1) ? 'v' : '<'));
        }
    }
}
// Recursive sink finder with memoization. Input: cell & map info. Output: memoR, memoC, sr, sc, calls.
void findSinkMem(int r, int c, int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], int memoR[][MAX_C], int memoC[][MAX_C], int &sr, int &sc, long long &calls) {
    calls++;
    if (memoR[r][c] != -1) { sr = memoR[r][c]; sc = memoC[r][c]; return; }
    int nr, nc; char arr;
    findBestNeighbor(r, c, rows, cols, dir, h, cellType, nr, nc, arr);
    if (nr == r && nc == c) { sr = r; sc = c; }
    else findSinkMem(nr, nc, rows, cols, dir, h, cellType, memoR, memoC, sr, sc, calls);
    memoR[r][c] = sr; memoC[r][c] = sc;
}
// Recursive sink finder without memoization. Input: cell & map info. Output: sr, sc, calls.
void findSinkNoMem(int r, int c, int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], int &sr, int &sc, long long &calls) {
    calls++;
    int nr, nc; char arr;
    findBestNeighbor(r, c, rows, cols, dir, h, cellType, nr, nc, arr);
    if (nr == r && nc == c) { sr = r; sc = c; return; }
    findSinkNoMem(nr, nc, rows, cols, dir, h, cellType, sr, sc, calls);
}
// Sorts sinks by height, then row, then column. Input: numBasins. Output: sorted sink arrays.
void sortBasins(int numBasins, int bRow[], int bCol[], long long bHeight[], int bIsWell[]) {
    for (int i = 0; i < numBasins - 1; i++) {
        for (int j = i + 1; j < numBasins; j++) {
            bool swapIt = (bHeight[j] < bHeight[i]) || (bHeight[j] == bHeight[i] && (bRow[j] < bRow[i] || (bRow[j] == bRow[i] && bCol[j] < bCol[i])));
            if (swapIt) {
                int tr = bRow[i]; bRow[i] = bRow[j]; bRow[j] = tr;
                int tc = bCol[i]; bCol[i] = bCol[j]; bCol[j] = tc;
                long long th = bHeight[i]; bHeight[i] = bHeight[j]; bHeight[j] = th;
                int tw = bIsWell[i]; bIsWell[i] = bIsWell[j]; bIsWell[j] = tw;
            }
        }
    }
}
// Finds flows, sinks, basin names, and rain totals. Input: map & rain. Output: maps, basins, call counts.
void analyzeBasins(int rows, int cols, int dir, const long long h[][MAX_C], const int cellType[][MAX_C], const long long rain[][MAX_C], char flowMap[][MAX_C], char basinMap[][MAX_C], int bRow[], int bCol[], long long bHeight[], int bIsWell[], int bCells[], long long bWater[], int &numBasins, long long &cMem, long long &cNoMem) {
    int memoR[MAX_R][MAX_C], memoC[MAX_R][MAX_C], sinkR[MAX_R][MAX_C], sinkC[MAX_R][MAX_C];
    for (int i = 0; i < rows; i++) for (int j = 0; j < cols; j++) { memoR[i][j] = -1; memoC[i][j] = -1; }
    cMem = 0; cNoMem = 0; numBasins = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int nr, nc, sr1, sc1, sr2, sc2;
            findBestNeighbor(i, j, rows, cols, dir, h, cellType, nr, nc, flowMap[i][j]);
            if (cellType[i][j] == 2) { basinMap[i][j] = '#'; continue; }
            findSinkMem(i, j, rows, cols, dir, h, cellType, memoR, memoC, sr1, sc1, cMem);
            findSinkNoMem(i, j, rows, cols, dir, h, cellType, sr2, sc2, cNoMem);
            sinkR[i][j] = sr1; sinkC[i][j] = sc1;
            if (sr1 == i && sc1 == j) {
                bRow[numBasins] = i; bCol[numBasins] = j; bHeight[numBasins] = h[i][j];
                bIsWell[numBasins] = (cellType[i][j] == 1) ? 1 : 0; bCells[numBasins] = 0; bWater[numBasins] = 0;
                numBasins++;
            }
        }
    }
    sortBasins(numBasins, bRow, bCol, bHeight, bIsWell);
    for (int i = 0; i < rows; i++) for (int j = 0; j < cols; j++) {
        if (cellType[i][j] == 2) continue;
        for (int b = 0; b < numBasins; b++) if (sinkR[i][j] == bRow[b] && sinkC[i][j] == bCol[b]) {
            basinMap[i][j] = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
            bCells[b]++; bWater[b] += rain[i][j] * 200; break;
        }
    }
}
// Computes P4 signature. Input: map & basin data. Output: P4.
long long calcP4Sig(int rows, int cols, const long long h[][MAX_C], const char basinMap[][MAX_C], int numBasins, const int bRow[], const int bCol[], const int bCells[], const long long bWater[], long long cMem, long long cNoMem) {
    long long s = 0;
    for (int i = 0; i < rows; i++) for (int j = 0; j < cols; j++) addSig(s, h[i][j]);
    for (int i = 0; i < rows; i++) for (int j = 0; j < cols; j++) addSig(s, (long long)basinMap[i][j]);
    for (int b = 0; b < numBasins; b++) { addSig(s, bRow[b]); addSig(s, bCol[b]); addSig(s, bCells[b]); addSig(s, bWater[b]); }
    addSig(s, cMem); addSig(s, cNoMem);
    return s;
}
// Prints Part 4 maps, table, calls, and P4. Input: map & basin data, isTest. Output: console.
void printMapPart(int rows, int cols, const long long h[][MAX_C], const char flowMap[][MAX_C], const char basinMap[][MAX_C], int numBasins, const int bRow[], const int bCol[], const long long bHeight[], const int bIsWell[], const int bCells[], const long long bWater[], long long cMem, long long cNoMem, long long p4, bool isTest) {
    if (!isTest) {
        cout << "--- PART 4: MAP THE VALLEY ---\nHeight Map:\n";
        for (int i = 0; i < rows; i++) { for (int j = 0; j < cols; j++) cout << setw(4) << h[i][j]; cout << "\n"; }
    }
    cout << "Flow Map:\n";
    for (int i = 0; i < rows; i++) { for (int j = 0; j < cols; j++) cout << flowMap[i][j] << " "; cout << "\n"; }
    cout << "Basin Map:\n";
    for (int i = 0; i < rows; i++) { for (int j = 0; j < cols; j++) cout << basinMap[i][j] << " "; cout << "\n"; }
    cout << "Basin  Sink      Height  Type     Cells      Water\n";
    for (int b = 0; b < numBasins; b++) {
        char name = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
        cout << "  " << name << "    (" << setw(2) << bRow[b] << "," << setw(2) << bCol[b] << ")  " << setw(6) << bHeight[b]
             << "  " << (bIsWell[b] ? "WELL   " : "NATURAL") << "  " << setw(5) << bCells[b] << "  " << setw(9) << bWater[b] << "\n";
    }
    cout << "Calls with memory = " << cMem << ", without memory = " << cNoMem << "\n";
    if (!isTest) cout << "P4 SIGNATURE = " << p4 << "\n";
}
// Runs Part 4 and returns P4. Input: id, params, doPrint. Output: basinM, bWater, numBasins, P4.
long long runMapPart(long long id, const long long params[], char basinM[][MAX_C], long long bWater[], int &numBasins, bool doPrint) {
    long long hMap[MAX_R][MAX_C], rMap[MAX_R][MAX_C], bHeight[MAX_R * MAX_C], cMem = 0, cNoMem = 0;
    int cellT[MAX_R][MAX_C], bRow[MAX_R * MAX_C], bCol[MAX_R * MAX_C], bWell[MAX_R * MAX_C], bCells[MAX_R * MAX_C];
    char flowM[MAX_R][MAX_C];
    int rows = (int)params[5], cols = (int)params[6];
    buildValleyMap(id, rows, cols, (int)params[7], (int)params[9], (int)params[10], hMap, cellT, rMap);
    analyzeBasins(rows, cols, (int)params[8], hMap, cellT, rMap, flowM, basinM, bRow, bCol, bHeight, bWell, bCells, bWater, numBasins, cMem, cNoMem);
    long long p4 = calcP4Sig(rows, cols, hMap, basinM, numBasins, bRow, bCol, bCells, bWater, cMem, cNoMem);
    if (doPrint) printMapPart(rows, cols, hMap, flowM, basinM, numBasins, bRow, bCol, bHeight, bWell, bCells, bWater, cMem, cNoMem, p4, false);
    return p4;
}
// Generates connected reservoir pipes. Input: id, nr. Output: adj, pipeU, pipeV, numPipes.
void generatePipes(long long id, int nr, int adj[][MAX_NR], int pipeU[], int pipeV[], int &numPipes) {
    long long st = 0;
    startPart(st, id, 5);
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) adj[i][j] = 0;
    for (int u = 0; u < nr; u++) for (int v = u + 1; v < nr; v++) {
        if (rnd(st, 1, 100) <= 40) { adj[u][v] = 1; adj[v][u] = 1; }
    }
    for (int v = 1; v < nr; v++) {
        bool hasPrev = false;
        for (int u = 0; u < v; u++) if (adj[u][v] == 1) { hasPrev = true; break; }
        if (!hasPrev) { adj[v - 1][v] = 1; adj[v][v - 1] = 1; }
    }
    numPipes = 0;
    for (int u = 0; u < nr; u++) for (int v = u + 1; v < nr; v++) {
        if (adj[u][v] == 1) { pipeU[numPipes] = u; pipeV[numPipes] = v; numPipes++; }
    }
}
// Multiplies nr x nr matrices mod MOD_WALK. Input: nr, a, b. Output: res.
void matMult(int nr, const long long a[][MAX_NR], const long long b[][MAX_NR], long long res[][MAX_NR]) {
    long long tmp[MAX_NR][MAX_NR];
    for (int i = 0; i < nr; i++) {
        for (int j = 0; j < nr; j++) {
            long long sum = 0;
            for (int k = 0; k < nr; k++) sum = (sum + (a[i][k] * b[k][j]) % MOD_WALK) % MOD_WALK;
            tmp[i][j] = sum;
        }
    }
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) res[i][j] = tmp[i][j];
}
// Recursively computes a^k mod MOD_WALK. Input: nr, a, k. Output: res, mults.
void matPowerRec(int nr, const long long a[][MAX_NR], int k, long long res[][MAX_NR], long long &mults) {
    if (k == 1) {
        for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) res[i][j] = a[i][j];
        return;
    }
    long long half[MAX_NR][MAX_NR];
    matPowerRec(nr, a, k / 2, half, mults);
    matMult(nr, half, half, res);
    mults++;
    if (k % 2 == 1) { matMult(nr, res, a, res); mults++; }
}
// Recursive determinant expansion along row 0. Input: s, m. Output: calls, determinant.
long long detRec(int s, const long long m[][MAX_NR], long long &calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0, sub[MAX_NR][MAX_NR];
    for (int col = 0; col < s; col++) {
        for (int r = 1; r < s; r++) {
            int sc = 0;
            for (int c = 0; c < s; c++) if (c != col) sub[r - 1][sc++] = m[r][c];
        }
        long long d = detRec(s - 1, sub, calls);
        if (col % 2 == 0) total += m[0][col] * d;
        else total -= m[0][col] * d;
    }
    return total;
}
// DFS helper over selected pipe group. Input: u, nr, gAdj. Output: vis.
void visitGroupRec(int u, int nr, const int gAdj[][MAX_NR], int vis[]) {
    vis[u] = 1;
    for (int v = 0; v < nr; v++) if (gAdj[u][v] == 1 && vis[v] == 0) visitGroupRec(v, nr, gAdj, vis);
}
// Recursive search over pipe subsets of size nr-1. Input: idx, chosen, nr, numPipes, pipeU, pipeV, gAdj. Output: groupsChecked, plansFound.
void searchGroupsRec(int idx, int chosen, int nr, int numPipes, const int pipeU[], const int pipeV[], int gAdj[][MAX_NR], long long &groupsChecked, long long &plansFound) {
    if (chosen == nr - 1) {
        groupsChecked++;
        int vis[MAX_NR];
        for (int i = 0; i < nr; i++) vis[i] = 0;
        visitGroupRec(0, nr, gAdj, vis);
        bool allVis = true;
        for (int i = 0; i < nr; i++) if (vis[i] == 0) { allVis = false; break; }
        if (allVis) plansFound++;
        return;
    }
    if (idx == numPipes || chosen + (numPipes - idx) < nr - 1) return;
    int u = pipeU[idx], v = pipeV[idx];
    gAdj[u][v] = 1; gAdj[v][u] = 1;
    searchGroupsRec(idx + 1, chosen + 1, nr, numPipes, pipeU, pipeV, gAdj, groupsChecked, plansFound);
    gAdj[u][v] = 0; gAdj[v][u] = 0;
    searchGroupsRec(idx + 1, chosen, nr, numPipes, pipeU, pipeV, gAdj, groupsChecked, plansFound);
}
// Computes P5 signature. Input: Part 5 metrics. Output: P5.
long long calcP5Sig(int nr, int numPipes, const int pipeU[], const int pipeV[], const long long w[][MAX_NR], long long m1, long long m2, long long pl1, long long dCalls, long long gChk, long long pl2) {
    long long s = 0;
    addSig(s, nr); addSig(s, numPipes);
    for (int i = 0; i < numPipes; i++) { addSig(s, pipeU[i]); addSig(s, pipeV[i]); }
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) addSig(s, w[i][j]);
    addSig(s, m1); addSig(s, m2);
    addSig(s, pl1); addSig(s, dCalls); addSig(s, gChk); addSig(s, pl2);
    return s;
}
// Prints Part 5 matrices, counts, and P5. Input: Part 5 data. Output: console.
void printPipesPart(int nr, int numPipes, const int pipeU[], const int pipeV[], const int adj[][MAX_NR], const long long a2diag[], const long long w[][MAX_NR], long long m1, long long m2, long long pl1, long long dCalls, long long gChk, long long pl2, long long p5) {
    cout << "--- PART 5: CONNECT THE RESERVOIRS ---\nPipes (" << numPipes << "):";
    for (int i = 0; i < numPipes; i++) cout << " " << (char)('A' + pipeU[i]) << (char)('A' + pipeV[i]);
    cout << "\nMatrix A:\n";
    for (int i = 0; i < nr; i++) { for (int j = 0; j < nr; j++) cout << " " << adj[i][j]; cout << "\n"; }
    cout << "Diagonal of A^2:";
    for (int i = 0; i < nr; i++) cout << " " << a2diag[i];
    cout << "\nMatrix W = A^K:\n";
    for (int i = 0; i < nr; i++) { for (int j = 0; j < nr; j++) cout << setw(8) << w[i][j]; cout << "\n"; }
    cout << "Multiplications: Method 1 = " << m1 << ", Method 2 = " << m2 << "\n";
    cout << "Plans: det = " << pl1 << " (det calls " << dCalls << "), brute = " << pl2 << " (groups checked " << gChk << ")\n";
    cout << "P5 SIGNATURE = " << p5 << "\n";
}
// Runs Part 5 and returns P5. Input: id, nr, kWalk, doPrint. Output: P5.
long long runPipesPart(long long id, int nr, int kWalk, bool doPrint) {
    int adj[MAX_NR][MAX_NR], gAdj[MAX_NR][MAX_NR], pipeU[MAX_PIPES], pipeV[MAX_PIPES], numPipes = 0;
    long long aMat[MAX_NR][MAX_NR], w1[MAX_NR][MAX_NR], w2[MAX_NR][MAX_NR], a2Mat[MAX_NR][MAX_NR], a2diag[MAX_NR], lap[MAX_NR][MAX_NR];
    generatePipes(id, nr, adj, pipeU, pipeV, numPipes);
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) {
        aMat[i][j] = adj[i][j]; w1[i][j] = adj[i][j]; gAdj[i][j] = 0; lap[i][j] = (adj[i][j] ? -1 : 0);
    }
    matMult(nr, aMat, aMat, a2Mat);
    for (int i = 0; i < nr; i++) { a2diag[i] = a2Mat[i][i]; lap[i][i] = a2diag[i]; }
    long long m1 = 0, m2 = 0, dCalls = 0, gChk = 0, pl2 = 0;
    for (int step = 1; step < kWalk; step++) { matMult(nr, w1, aMat, w1); m1++; }
    matPowerRec(nr, aMat, kWalk, w2, m2);
    long long pl1 = detRec(nr - 1, lap, dCalls);
    searchGroupsRec(0, 0, nr, numPipes, pipeU, pipeV, gAdj, gChk, pl2);
    long long p5 = calcP5Sig(nr, numPipes, pipeU, pipeV, w2, m1, m2, pl1, dCalls, gChk, pl2);
    if (doPrint) printPipesPart(nr, numPipes, pipeU, pipeV, adj, a2diag, w2, m1, m2, pl1, dCalls, gChk, pl2, p5);
    return p5;
}
// Decodes RLE report and verifies match with basinMap. Input: rows, cols, basinMap, report, rptLen. Output: match flag.
bool decodeSmsCheck(int rows, int cols, const char basinMap[][MAX_C], const char report[], int rptLen) {
    char dec[MAX_R][MAX_C];
    int p = 12, dr = 0, dc = 0;
    while (p < rptLen && dr < rows) {
        if (report[p] == '/') { dr++; dc = 0; p++; continue; }
        int cnt = 0;
        while (p < rptLen && report[p] >= '0' && report[p] <= '9') { cnt = cnt * 10 + (report[p] - '0'); p++; }
        if (cnt == 0) cnt = 1;
        char ch = report[p++];
        for (int k = 0; k < cnt && dc < cols; k++) dec[dr][dc++] = ch;
    }
    if (dr != rows - 1 || dc != cols) return false;
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) if (dec[r][c] != basinMap[r][c]) return false;
    return true;
}
// Builds SMS report, length, SMS count, hash, and round-trip check. Input: id, rows, cols, basinMap. Output: report & metrics.
void buildSmsReport(long long id, int rows, int cols, const char basinMap[][MAX_C], char report[], int &rptLen, long long &smsNeeded, long long &rptHash, bool &roundOk) {
    int pos = 0;
    const char hdr[6] = "KAREZ";
    for (int i = 0; i < 5; i++) report[pos++] = hdr[i];
    long long div = 100000;
    for (int i = 0; i < 6; i++) { report[pos++] = (char)('0' + (id / div) % 10); div /= 10; }
    report[pos++] = ':';
    for (int r = 0; r < rows; r++) {
        int c = 0;
        while (c < cols) {
            char ch = basinMap[r][c]; int cnt = 0;
            while (c < cols && basinMap[r][c] == ch) { cnt++; c++; }
            if (cnt > 1) {
                if (cnt >= 10) report[pos++] = (char)('0' + cnt / 10);
                report[pos++] = (char)('0' + cnt % 10);
            }
            report[pos++] = ch;
        }
        if (r + 1 < rows) report[pos++] = '/';
    }
    report[pos] = '\0';
    rptLen = pos;
    smsNeeded = (rptLen + 159) / 160;
    rptHash = 0;
    for (int i = 0; i < rptLen; i++) rptHash = (rptHash * 131 + (long long)report[i]) % MOD_SIG;
    roundOk = decodeSmsCheck(rows, cols, basinMap, report, rptLen);
}
// Shares basin water among mohallas in each basin. Input: n, rows, cols, numBasins, basinMap, bWater, mLR, mLC, mDem. Output: mBasin, mGot, deliv, cutOff, wLeft.
void computeBasinSupply(int n, int rows, int cols, int numBasins, const char basinMap[][MAX_C], const long long bWater[], const int mLR[], const int mLC[], const long long mDem[], char mBasin[], long long mGot[], long long &deliv, int &cutOff, long long &wLeft) {
    deliv = 0; cutOff = 0; wLeft = 0;
    for (int i = 0; i < n; i++) {
        mBasin[i] = basinMap[mLR[i] * rows / 100][mLC[i] * cols / 100];
        mGot[i] = 0;
        if (mBasin[i] == '#') cutOff++;
    }
    for (int b = 0; b < numBasins; b++) {
        char bName = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
        long long subDem[MAX_N], subGot[MAX_N], totDem = 0;
        int subIds[MAX_N], cnt = 0;
        for (int i = 0; i < n; i++) if (mBasin[i] == bName) { subIds[cnt] = i; subDem[cnt++] = mDem[i]; totDem += mDem[i]; }
        if (cnt == 0) { wLeft += bWater[b]; continue; }
        if (totDem <= bWater[b]) {
            for (int k = 0; k < cnt; k++) { mGot[subIds[k]] = subDem[k]; deliv += subDem[k]; }
            wLeft += (bWater[b] - totDem);
        } else {
            runPolicyB(cnt, bWater[b], totDem, subDem, subIds, subGot);
            for (int k = 0; k < cnt; k++) { mGot[subIds[k]] = subGot[k]; deliv += subGot[k]; }
        }
    }
}
// Computes P6 signature. Input: Part 6 metrics. Output: P6.
long long calcP6Sig(int n, int rptLen, long long smsNeeded, long long rptHash, const char mBasin[], const long long mGot[], long long deliv, long long wLeft) {
    long long s = 0;
    addSig(s, rptLen); addSig(s, smsNeeded); addSig(s, rptHash);
    for (int i = 0; i < n; i++) { addSig(s, (long long)mBasin[i]); addSig(s, mGot[i]); }
    addSig(s, deliv); addSig(s, wLeft);
    return s;
}
// Prints Part 6 report, table, totals, and P6. Input: Part 6 data. Output: console.
void printReportPart(int n, const char mCode[][7], const char mBasin[], const long long mDem[], const long long mGot[], int rptLen, long long smsNeeded, long long rptHash, bool roundOk, const char report[], long long deliv, int cutOff, long long wLeft, long long p6) {
    cout << "--- PART 6: SMS REPORT & BASIN SUPPLY ---\nReport: " << report << "\n";
    cout << "Length=" << rptLen << ", SMS=" << smsNeeded << ", Hash=" << rptHash << "\nROUND TRIP: " << (roundOk ? "OK" : "FAILED") << "\n";
    cout << "No  Code    Basin   Demand     Received   Pct\n";
    for (int i = 0; i < n; i++) {
        cout << setw(2) << (i + 1) << "  " << mCode[i] << "    " << mBasin[i] << "    "
             << setw(7) << mDem[i] << "  " << setw(10) << mGot[i] << "  " << setw(3) << (mGot[i] * 100 / mDem[i]) << "%\n";
    }
    cout << "Total delivered=" << deliv << ", cut off=" << cutOff << ", water left=" << wLeft << "\nP6 SIGNATURE = " << p6 << "\n";
}
// Runs Part 6 and returns P6. Input: id, params, basin & mohalla data, doPrint. Output: P6.
long long runReportPart(long long id, const long long params[], int numBasins, const char basinM[][MAX_C], const long long bWater[], const char mCode[][7], const int mLR[], const int mLC[], const long long mDem[], bool doPrint) {
    char report[MAX_RPT], mBasin[MAX_N];
    int rptLen = 0, cutOff = 0, n = (int)params[0];
    long long smsN = 0, rHash = 0, mGot[MAX_N], deliv = 0, wLeft = 0;
    bool roundOk = false;
    buildSmsReport(id, (int)params[5], (int)params[6], basinM, report, rptLen, smsN, rHash, roundOk);
    computeBasinSupply(n, (int)params[5], (int)params[6], numBasins, basinM, bWater, mLR, mLC, mDem, mBasin, mGot, deliv, cutOff, wLeft);
    long long p6 = calcP6Sig(n, rptLen, smsN, rHash, mBasin, mGot, deliv, wLeft);
    if (doPrint) printReportPart(n, mCode, mBasin, mDem, mGot, rptLen, smsN, rHash, roundOk, report, deliv, cutOff, wLeft, p6);
    return p6;
}
// Finds mohalla by code (case-insensitive) via binary search on sorted indices. Input: n, mohalla data, query. Output: console.
void findMohallaByCode(int n, const char mCode[][7], const char mType[], const int mSize[], const long long mDem[], const int mLR[], const int mLC[], const char query[]) {
    char qUpper[MAX_LINE];
    strCopy(qUpper, query);
    toUpperStr(qUpper);
    int idx[MAX_N];
    for (int i = 0; i < n; i++) idx[i] = i;
    for (int i = 0; i < n - 1; i++) for (int j = i + 1; j < n; j++) {
        if (strCmp(mCode[idx[j]], mCode[idx[i]]) < 0) { int t = idx[i]; idx[i] = idx[j]; idx[j] = t; }
    }
    int lo = 0, hi = n - 1, cmps = 0, found = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2; cmps++;
        int c = strCmp(mCode[idx[mid]], qUpper);
        if (c == 0) { found = idx[mid]; break; }
        else if (c < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    if (found != -1) {
        cout << "FOUND mohalla " << (found + 1) << ": " << mCode[found] << ", type " << mType[found]
             << ", size " << mSize[found] << ", demand " << mDem[found] << ", loc (" << mLR[found] << "," << mLC[found]
             << ") in " << cmps << " comparisons\n";
    } else cout << "NOT FOUND: " << qUpper << " (" << cmps << " comparisons)\n";
}
// Runs TESTMAP command on r x c heights. Input: r, c, dir, stdin. Output: console.
void runTestMap(int r, int c, int dir) {
    long long h[MAX_R][MAX_C], rain[MAX_R][MAX_C], bHeight[MAX_R * MAX_C], bWater[MAX_R * MAX_C], cMem = 0, cNoMem = 0;
    int cellType[MAX_R][MAX_C], bRow[MAX_R * MAX_C], bCol[MAX_R * MAX_C], bIsWell[MAX_R * MAX_C], bCells[MAX_R * MAX_C], numBasins = 0;
    char line[MAX_LINE], words[MAX_C][MAX_LINE], flowMap[MAX_R][MAX_C], basinMap[MAX_R][MAX_C];
    for (int i = 0; i < r; i++) {
        cin.getline(line, MAX_LINE);
        splitWords(line, words, c);
        for (int j = 0; j < c; j++) { long long val = 0; parseNonNegInt(words[j], val); h[i][j] = val; cellType[i][j] = 0; rain[i][j] = 0; }
    }
    analyzeBasins(r, c, dir, h, cellType, rain, flowMap, basinMap, bRow, bCol, bHeight, bIsWell, bCells, bWater, numBasins, cMem, cNoMem);
    printMapPart(r, c, h, flowMap, basinMap, numBasins, bRow, bCol, bHeight, bIsWell, bCells, bWater, cMem, cNoMem, 0, true);
}
// Runs TESTPIPES command on nr reservoirs and m pipes. Input: nr, m, stdin. Output: console.
void runTestPipes(int nr, int m) {
    int adj[MAX_NR][MAX_NR], gAdj[MAX_NR][MAX_NR], pipeU[MAX_PIPES], pipeV[MAX_PIPES], numPipes = 0;
    long long lap[MAX_NR][MAX_NR], dCalls = 0, gChk = 0, pl2 = 0;
    char line[MAX_LINE], words[4][MAX_LINE];
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) { adj[i][j] = 0; gAdj[i][j] = 0; lap[i][j] = 0; }
    for (int k = 0; k < m; k++) {
        cin.getline(line, MAX_LINE);
        splitWords(line, words, 4); toUpperStr(words[0]); toUpperStr(words[1]);
        int u = words[0][0] - 'A', v = words[1][0] - 'A';
        if (u > v) { int t = u; u = v; v = t; }
        if (u >= 0 && v < nr && u != v && adj[u][v] == 0) { adj[u][v] = 1; adj[v][u] = 1; pipeU[numPipes] = u; pipeV[numPipes] = v; numPipes++; }
    }
    for (int i = 0; i < nr; i++) {
        int deg = 0;
        for (int j = 0; j < nr; j++) if (adj[i][j] == 1) { deg++; lap[i][j] = -1; }
        lap[i][i] = deg;
    }
    long long pl1 = (nr > 1) ? detRec(nr - 1, lap, dCalls) : 1;
    searchGroupsRec(0, 0, nr, numPipes, pipeU, pipeV, gAdj, gChk, pl2);
    cout << "TESTPIPES (" << nr << " reservoirs, " << numPipes << " pipes): det = " << pl1
         << " (calls " << dCalls << "), brute = " << pl2 << " (groups " << gChk << ")\n";
}
// Executes control room command cmdId. Input: cmdId, words, wCnt, hasId, curId. Output: state, running, console.
void dispatchCommand(int cmdId, const char words[][MAX_LINE], int wCnt, bool &hasId, long long &curId, bool &running) {
    if (cmdId == 15) { running = false; return; }
    if (cmdId == 14) { cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT, FIND code, TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT\n"; return; }
    if (cmdId == 1) {
        long long v = 0;
        if (wCnt < 2) { cout << "ERROR: missing value\n"; return; }
        if (!parseNonNegInt(words[1], v)) { cout << "ERROR: bad number\n"; return; }
        if (v > 999999) { cout << "ERROR: ID must be from 0 to 999999\n"; return; }
        hasId = true; curId = v;
    } else if (!hasId) { cout << "ERROR: give ID first\n"; return; }
    long long params[13], mDem[MAX_N], totalD = 0, bWater[MAX_R * MAX_C];
    computeParams(curId, params);
    long long p0 = calcP0Sig(params);
    if (cmdId == 1 || cmdId == 2) { printParams(params, p0); return; }
    if (cmdId == 10 || cmdId == 11) {
        long long a = 0, b = 0;
        if (wCnt < 3) { cout << "ERROR: missing value\n"; return; }
        if (!parseNonNegInt(words[1], a) || !parseNonNegInt(words[2], b)) { cout << "ERROR: bad number\n"; return; }
        if (cmdId == 10) runTestMap((int)a, (int)b, (int)params[8]);
        else runTestPipes((int)a, (int)b);
        return;
    }
    char mType[MAX_N], mCode[MAX_N][7], basinM[MAX_R][MAX_C];
    int mSize[MAX_N], mLR[MAX_N], mLC[MAX_N], numBasins = 0, n = (int)params[0];
    generateMohallas(curId, n, mType, mSize, mCode, mLR, mLC, mDem, totalD);
    long long p1 = calcP1Sig(n, mType, mSize, mCode, mLR, mLC, mDem, totalD);
    if (cmdId == 3) { printPeople(n, mType, mSize, mCode, mLR, mLC, mDem, totalD, p1); return; }
    if (cmdId == 9) { if (wCnt < 2) cout << "ERROR: missing value\n"; else findMohallaByCode(n, mCode, mType, mSize, mDem, mLR, mLC, words[1]); return; }
    bool allFlag = (cmdId == 12);
    if (allFlag) { printParams(params, p0); printPeople(n, mType, mSize, mCode, mLR, mLC, mDem, totalD, p1); }
    long long p2 = runSharePart(n, (int)params[2], params[1], totalD, mType, mDem, cmdId == 4 || allFlag);
    if (cmdId == 4) return;
    long long p3 = runTankerPart(curId, (int)params[3], params[4], cmdId == 5 || allFlag);
    if (cmdId == 5) return;
    long long p4 = runMapPart(curId, params, basinM, bWater, numBasins, cmdId == 6 || allFlag);
    if (cmdId == 6) return;
    long long p5 = runPipesPart(curId, (int)params[11], (int)params[12], cmdId == 7 || allFlag);
    if (cmdId == 7) return;
    long long p6 = runReportPart(curId, params, numBasins, basinM, bWater, mCode, mLR, mLC, mDem, cmdId == 8 || allFlag);
    if (cmdId == 8) return;
    long long fin = 0;
    addSig(fin, p0); addSig(fin, p1); addSig(fin, p2); addSig(fin, p3); addSig(fin, p4); addSig(fin, p5); addSig(fin, p6);
    cout << "P0=" << p0 << " P1=" << p1 << " P2=" << p2 << " P3=" << p3 << " P4=" << p4 << " P5=" << p5 << " P6=" << p6 << " FINAL=" << fin << "\n";
}
// Reads command lines from stdin until QUIT or EOF. Input: stdin. Output: console.
int main() {
    cout << "KAREZ-26 by Muhammad Abdullah, CMS ID 602525.\n";
    const char cmds[15][12] = {"ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES", "REPORT", "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"};
    char line[MAX_LINE], words[10][MAX_LINE];
    bool hasId = false, running = true;
    long long curId = 0;
    while (running && cin.getline(line, MAX_LINE)) {
        cout << ">> " << line << "\n";
        int wCnt = splitWords(line, words, 10);
        if (wCnt == 0) continue;
        toUpperStr(words[0]);
        int cmdId = 0;
        for (int i = 0; i < 15; i++) if (strCmp(words[0], cmds[i]) == 0) { cmdId = i + 1; break; }
        switch (cmdId) {
            case 0: cout << "ERROR: unknown command\n"; break;
            default: dispatchCommand(cmdId, words, wCnt, hasId, curId, running); break;
        }
    }
    return 0;
}