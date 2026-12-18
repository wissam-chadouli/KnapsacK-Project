// dp_algos.cpp : Top-Down, Bottom-Up et remontée des objets choisis
#include "dp_algos.h"

#include <algorithm>
#include <chrono>
#include <new>
#include <stdexcept>

#ifdef _WIN32
  #include <windows.h>
#else
  #include <pthread.h>
#endif

using Clock = std::chrono::steady_clock;
static double elapsedMs(Clock::time_point t0) {
    return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
}

// ---------------------------------------------------------------- remontée
// get(i, w) rend V(i, w). L'objet i est choisi si V(i, w) != V(i-1, w).
template <class Get>
static std::vector<int> backtrack(const Instance& ins, Get get) {
    std::vector<int> chosen;
    long long w = ins.W;
    for (int i = static_cast<int>(ins.items.size()); i >= 1; --i) {
        if (get(i, w) != get(i - 1, w)) {
            chosen.push_back(i);
            w -= ins.items[i - 1].weight;
        }
    }
    std::reverse(chosen.begin(), chosen.end());
    return chosen;
}

// ---------------------------------------------------------------- Bottom-Up
Result bottomUp(const Instance& ins) {
    auto t0 = Clock::now();
    const size_t n = ins.items.size(), cols = static_cast<size_t>(ins.W) + 1;
    std::vector<double> T((n + 1) * cols, 0.0);      // ligne 0 = cas de base

    for (size_t i = 1; i <= n; ++i) {
        const Item& it = ins.items[i - 1];
        const double* prev = &T[(i - 1) * cols];
        double* cur = &T[i * cols];
        for (long long w = 0; w <= ins.W; ++w) {
            double best = prev[w];                                   // sans l'objet i
            if (it.weight <= w)
                best = std::max(best, prev[w - it.weight] + it.value); // avec l'objet i
            cur[w] = best;
        }
    }

    Result r;
    r.best = T[n * cols + ins.W];
    r.chosen = backtrack(ins, [&](int i, long long w) { return T[i * cols + w]; });
    r.states = n * cols;
    r.ms = elapsedMs(t0);
    return r;
}

// ---------------------------------------------------------------- Top-Down
namespace {

struct TopDownSolver {
    const Instance& ins;
    size_t cols;
    std::vector<double> memo;   // -1 = pas encore calculé (les valeurs sont >= 0)
    size_t states = 0;

    explicit TopDownSolver(const Instance& in)
        : ins(in), cols(static_cast<size_t>(in.W) + 1),
          memo((in.items.size() + 1) * cols, -1.0) {}

    double solve(int i, long long w) {
        if (i == 0) return 0.0;                      // cas de base
        double& m = memo[i * cols + w];
        if (m >= 0) return m;                        // déjà calculé
        const Item& it = ins.items[i - 1];
        double best = solve(i - 1, w);
        if (it.weight <= w)
            best = std::max(best, solve(i - 1, w - it.weight) + it.value);
        ++states;
        return m = best;
    }
};

struct TopDownJob { const Instance* ins; Result res; bool outOfMemory = false; };

void runTopDown(TopDownJob& job) {
    try {
        const Instance& ins = *job.ins;
        auto t0 = Clock::now();
        TopDownSolver s(ins);
        const int n = static_cast<int>(ins.items.size());
        job.res.best = s.solve(n, ins.W);
        // Tous les états lus par la remontée ont été calculés par la récursion.
        job.res.chosen = backtrack(ins, [&](int i, long long w) {
            return i == 0 ? 0.0 : s.memo[i * s.cols + w];
        });
        job.res.states = s.states;
        job.res.ms = elapsedMs(t0);
    } catch (const std::bad_alloc&) {
        job.outOfMemory = true;   // une exception ne doit pas sortir du thread
    }
}

#ifdef _WIN32
DWORD WINAPI entry(LPVOID p) { runTopDown(*static_cast<TopDownJob*>(p)); return 0; }
#else
void* entry(void* p) { runTopDown(*static_cast<TopDownJob*>(p)); return nullptr; }
#endif

}  // namespace

// La pile par défaut ne fait que 1 Mo sous Windows (souvent 8 Mo sous Linux) :
// on la dimensionne selon n pour éviter le débordement.
Result topDown(const Instance& ins) {
    TopDownJob job{&ins, {}};
    const size_t stack = (16u << 20) + ins.items.size() * 256;
#ifdef _WIN32
    HANDLE t = CreateThread(nullptr, stack, entry, &job, STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr);
    if (!t) throw std::runtime_error("création du thread impossible");
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
#else
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, stack);
    pthread_t t;
    int err = pthread_create(&t, &attr, entry, &job);
    pthread_attr_destroy(&attr);
    if (err) throw std::runtime_error("création du thread impossible (pile trop grande ?)");
    pthread_join(t, nullptr);
#endif
    if (job.outOfMemory) throw std::bad_alloc();
    return job.res;
}

// ---------------------------------------------------------------- utilitaires
Result average(Result (*f)(const Instance&), const Instance& ins, int reps) {
    Result r;
    double total = 0;
    for (int k = 0; k < reps; ++k) { r = f(ins); total += r.ms; }
    r.ms = total / reps;
    return r;
}

bool valid(const Instance& ins, const Result& r) {
    double value = 0;
    long long weight = 0;
    for (int i : r.chosen) { value += ins.items[i - 1].value; weight += ins.items[i - 1].weight; }
    return weight <= ins.W && value == r.best;   // profits entiers : somme exacte
}
