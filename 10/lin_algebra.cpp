// this is the solution that actually worked. 
// Note, multithreading is not actually needed it's just there because I copy pasted the other codes for this

#include <bits/stdc++.h>
#include <thread>
#include <mutex>
#include <atomic>
#include <numeric>

#define all(a) a.begin(), a.end()
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

const int INF = 1e9;

// ---------------- Parsing ----------------

vector<int> extractFinState(const string &x) {
    int l = find(all(x), '{') - x.begin();
    int r = find(all(x), '}') - x.begin();
    vector<int> out;
    vector<int> commas = {l};
    for (int i = l; i < r; i++)
        if (x[i] == ',')
            commas.push_back(i);
    commas.push_back(r);
    for (int i = 0; i < (int)commas.size() - 1; i++) {
        int start = commas[i] + 1;
        int len   = commas[i + 1] - commas[i] - 1; // fixed length
        out.push_back(stoi(x.substr(start, len)));
    }
    return out;
}

vector<vector<int>> getStateChanges(const string &x) {
    vector<int> startIdxs, endIdxs;
    for (int i = 0; i < (int)x.size(); i++) {
        if (x[i] == '(') startIdxs.push_back(i);
        if (x[i] == ')') endIdxs.push_back(i);
    }

    vector<vector<int>> ops;
    for (int id = 0; id < (int)startIdxs.size(); id++) {
        int l = startIdxs[id] + 1, r = endIdxs[id];
        vector<int> commas = {l - 1};
        for (int i = l; i < r; i++)
            if (x[i] == ',')
                commas.push_back(i);
        commas.push_back(r);
        vector<int> op;
        for (int i = 0; i < (int)commas.size() - 1; i++) {
            int start = commas[i] + 1;
            int len   = commas[i + 1] - commas[i] - 1; // fixed length
            op.push_back(stoi(x.substr(start, len)));
        }
        ops.push_back(op);
    }
    return ops;
}

// ---------------- Linear algebra solver ----------------

bool solveIntSystemWithBruteFree(
    const vector<vector<int>> &A_int,
    const vector<int> &b_int,
    int maxVal,
    vector<long long> &x_out,
    double eps = 1e-9
) {
    int m = (int)A_int.size();
    if (m == 0) return false;
    int n = (int)A_int[0].size();
    if ((int)b_int.size() != m) return false;

    // Build augmented matrix M = [A | b] as doubles, size m x (n+1)
    vector<vector<double>> M(m, vector<double>(n + 1));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            M[i][j] = (double)A_int[i][j];
        M[i][n] = (double)b_int[i];
    }

    // Gauss–Jordan elimination to RREF, tracking pivot columns.
    int row = 0;
    vector<int> pivotRowForCol(n, -1); // pivotRowForCol[c] = row index or -1

    for (int col = 0; col < n && row < m; col++) {
        // Find pivot
        int pivot = row;
        for (int i = row + 1; i < m; i++) {
            if (fabs(M[i][col]) > fabs(M[pivot][col]))
                pivot = i;
        }
        if (fabs(M[pivot][col]) < eps) {
            // No pivot in this column
            continue;
        }

        // Swap pivot row to current row
        if (pivot != row)
            swap(M[row], M[pivot]);

        // Normalize pivot row so pivot is 1
        double div = M[row][col];
        for (int j = col; j <= n; j++)
            M[row][j] /= div;

        // Eliminate this column in all other rows
        for (int i = 0; i < m; i++) {
            if (i == row) continue;
            double factor = M[i][col];
            if (fabs(factor) < eps) continue;
            for (int j = col; j <= n; j++)
                M[i][j] -= factor * M[row][j];
        }

        pivotRowForCol[col] = row;
        row++;
    }

    int rank = row;

    // Check for inconsistency: a row like [0 0 ... 0 | nonzero]
    for (int i = 0; i < m; i++) {
        bool allZero = true;
        for (int j = 0; j < n; j++) {
            if (fabs(M[i][j]) > eps) {
                allZero = false;
                break;
            }
        }
        if (allZero && fabs(M[i][n]) > eps) {
            // 0 = nonzero -> no solution
            return false;
        }
    }

    // Collect free columns (those with no pivot)
    vector<int> freeCols;
    for (int c = 0; c < n; c++) {
        if (pivotRowForCol[c] == -1)
            freeCols.push_back(c);
    }

    x_out.assign(n, 0);

    // Helper lambda to test one full assignment of all variables
    auto checkAndAssignFromRREF = [&](vector<long long> &x) -> int {
        // x has free variables already set; compute pivot vars using RREF rows
        // For each pivot column c with pivot row r:
        // x_c = M[r][n] - sum_{j free} M[r][j] * x_j

        int sumCoefs = 0;
        for (int c = 0; c < n; c++) {
            int r = pivotRowForCol[c];
            if (r == -1) continue; // free variable, already set

            double val = M[r][n];
            // subtract contributions from all non-pivot columns
            for (int j : freeCols) {
                val -= M[r][j] * (double)x[j];
            }

            long long rounded = llround(val);
            if (fabs(val - rounded) > eps) {
                // not an integer
                return 0;
            }
            if (rounded < 0) {
                // not strictly positive
                return 0;
            }
            x[c] = rounded;
        }

        // Ensure all variables are positive integers and add coefs
        for (int i = 0; i < n; i++) {
            if (x[i] < 0)
                return false;
            sumCoefs += x[i];
        }

        // verify A_int * x == b_int exactly 
        for (int i = 0; i < m; i++) {
            long long sum = 0;
            for (int j = 0; j < n; j++)
                sum += (long long)A_int[i][j] * x[j];
            if (sum != (long long)b_int[i])
                return 0;
        }

        return sumCoefs;
    };

    int numFree = (int)freeCols.size();

    vector<long long> x(n, 0);
    bool found = false;
    int best = INF;

    function<void(int)> dfs = [&](int idx) {
        if (idx == numFree) {
            // All free variables chosen; try to compute pivot vars
            int val = checkAndAssignFromRREF(x);
            if (val) {
                if (val < best)
                    x_out = x, best = val;
                found = true;
            }
            return;
        }

        int col = freeCols[idx];
        for (int v = 0; v <= maxVal; v++) {
            x[col] = v;
            dfs(idx + 1);
        }
    };

    dfs(0);
    return found;
}

// ---------------- main ----------------

void printMatrix(const vector<vector<int> > &mat) {
    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat[i].size(); j++)
            cout << mat[i][j] << " ";
        cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read all lines
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        if (line == "faruk")
            break;
        if (!line.empty())
            lines.push_back(line);
    }

    int n = (int)lines.size();
    if (n == 0) {
        cout << 0 << "\n";
        return 0;
    }

    vector<int> results(n);

    // Decide number of worker threads
    unsigned hw = thread::hardware_concurrency();
    if (hw == 0) hw = 4;
    unsigned numThreads = min<unsigned>(hw, n);

    atomic<int> nextIdx{0};
    atomic<int> finished{0};
    mutex cout_mtx;

    vector<thread> workers;

    auto worker = [&]() {
        while (true) {
            int idx = nextIdx.fetch_add(1);
            if (idx >= n) return;

            const string &ln = lines[idx];

            vector<int> goalState = extractFinState(ln);
            vector<vector<int>> ops = getStateChanges(ln);

            vector<vector<int> > mat(goalState.size(), vector<int>(ops.size()));
            for (int i = 0; i < ops.size(); i++) {
                for (int j : ops[i])
                    mat[j][i] = 1;
            }

            int out = -1;
            vector<ll> ans;
            if (solveIntSystemWithBruteFree(mat, goalState, *max_element(all(goalState)), ans))
                out = accumulate(all(ans), 0LL);
            results[idx] = out;
            
            int done = ++finished;
            {
                lock_guard<mutex> lock(cout_mtx);
                cout << "done with line " << (idx + 1)
                     << " value is " << out << endl;
            }
        }
    };

    // Launch workers
    for (unsigned i = 0; i < numThreads; i++)
        workers.emplace_back(worker);

    // Join workers
    for (auto &t : workers)
        t.join();

    int finOut = accumulate(results.begin(), results.end(), 0);
    cout << finOut << "\n";

    return 0;
}
