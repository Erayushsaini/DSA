#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    if (!(cin >> N >> Q)) return 0;

  
    vector<int> mem(N + 1, 0);

    vector<bool> ever_allocated(205, false);

    vector<string> results;

    for (int q = 0; q < Q; ++q) {
        string op;
        cin >> op;

        if (op == "ALLOCATE") {
            int id, sz;
            cin >> id >> sz;

           
            int first_pos = -1, last_pos = -1;
            for (int i = 1; i <= N; ++i) {
                if (mem[i] == id) {
                    if (first_pos == -1) first_pos = i;
                    last_pos = i;
                }
            }

            if (first_pos != -1) {
        
                if (last_pos + sz <= N) {
                    bool can_extend = true;
                    for (int i = last_pos + 1; i <= last_pos + sz; ++i) {
                        if (mem[i] != 0) {
                            can_extend = false;
                            break;
                        }
                    }
                    if (can_extend) {
                        for (int i = last_pos + 1; i <= last_pos + sz; ++i) {
                            mem[i] = id;
                        }
                    }
                }
            } else {
                
                if (!ever_allocated[id]) {
                    int free_count = 0;
                    int start_idx = -1;
                    for (int i = 1; i <= N; ++i) {
                        if (mem[i] == 0) {
                            free_count++;
                            if (free_count == sz) {
                                start_idx = i - sz + 1;
                                break;
                            }
                        } else {
                            free_count = 0;
                        }
                    }
                    if (start_idx != -1) {
                        ever_allocated[id] = true;
                        for (int i = start_idx; i < start_idx + sz; ++i) {
                            mem[i] = id;
                        }
                    }
                }
            }
        } 
        else if (op == "FREE") {
            int id, sz;
            cin >> id >> sz;

            int current_size = 0;
            int last_pos = -1;
            for (int i = 1; i <= N; ++i) {
                if (mem[i] == id) {
                    current_size++;
                    last_pos = i;
                }
            }

            if (current_size > 0 && sz <= current_size) {
                for (int i = last_pos; i > last_pos - sz; --i) {
                    mem[i] = 0;
                }
            }
        } 
        else if (op == "COMPACT") {
            vector<int> compacted(N + 1, 0);
            int idx = 1;
            for (int i = 1; i <= N; ++i) {
                if (mem[i] != 0) {
                    compacted[idx++] = mem[i];
                }
            }
            mem = compacted;
        } 
        else if (op == "REPORT") {
            int total_free = 0;
            int largest_free = 0;
            int free_blocks = 0;
            int current_free = 0;

            for (int i = 1; i <= N; ++i) {
                if (mem[i] == 0) {
                    total_free++;
                    current_free++;
                    largest_free = max(largest_free, current_free);
                } else {
                    if (current_free > 0) {
                        free_blocks++;
                        current_free = 0;
                    }
                }
            }
            if (current_free > 0) {
                free_blocks++;
            }

            results.push_back(to_string(total_free) + " " + to_string(largest_free) + " " + to_string(free_blocks));
        }
    }

    for (int i = 0; i < (int)results.size(); ++i) {
        cout << results[i] << (i + 1 == (int)results.size() ? "" : "\n");
    }

    return 0;
}