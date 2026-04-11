//COMSC-210-5068, lab 26, Yang Liu
#include <iostream>
#include <fstream>
#include <chrono>
#include <string>
#include <algorithm>
#include <iomanip>
#include <vector>
#include <list>
#include <set>

using namespace std;
using namespace chrono;

struct TimingResult {
    string operation;
    long long vector_time;
    long long list_time;
    long long set_time;
};

//constants
const int NUM_SIMULATIONS = 15;

const int CURRENT = 0;
const int TOTALS = 1;

const int READ_OP   = 0;
const int SORT_OP   = 1;
const int INSERT_OP = 2;
const int DELETE_OP = 3;

const int VECTOR_DS = 0;
const int LIST_DS   = 1;
const int SET_DS    = 2;

//3D array
long long resultsData[2][4][3] = {0};

TimingResult runReadTest(const string& filename);
TimingResult runSortTest(vector<string>& vec, list<string>& lst, set<string>& st);
TimingResult runInsertTest(vector<string>& vec, list<string>& lst, set<string>& st);
TimingResult runDeleteTest(vector<string>& vec, list<string>& lst, set<string>& st);
void clearCurrent();
void accumulateResults();
void printAverage();

TimingResult runReadTest(const string& filename) {
    vector<string> vec;
    list<string> lst;
    set<string> st;
    string code;

    ifstream fin(filename);
    auto start = high_resolution_clock::now();
    while (fin >> code) {
        vec.push_back(code);
    }
    fin.close();
    auto end = high_resolution_clock::now();
    long long vec_time = duration_cast<nanoseconds>(end - start).count();

    fin.open(filename);
    start = high_resolution_clock::now();
    while (fin >> code) {
        lst.push_back(code);
    }
    fin.close();
    end = high_resolution_clock::now();
    long long lst_time = duration_cast<nanoseconds>(end - start).count();

    fin.open(filename);
    start = high_resolution_clock::now();
    while (fin >> code) {
        st.insert(code);
    }
    fin.close();
    end = high_resolution_clock::now();
    long long st_time = duration_cast<nanoseconds>(end - start).count();

    return {"Read", vec_time, lst_time, st_time};
}

TimingResult runSortTest(vector<string>& vec, list<string>& lst, set<string>& st) {
    auto start = high_resolution_clock::now();
    sort(vec.begin(), vec.end());
    auto end = high_resolution_clock::now();
    long long vec_time = duration_cast<nanoseconds>(end - start).count();

    start = high_resolution_clock::now();
    lst.sort();
    end = high_resolution_clock::now();
    long long lst_time = duration_cast<nanoseconds>(end - start).count();

    return {"Sort", vec_time, lst_time, -1};
}

TimingResult runInsertTest(vector<string>& vec, list<string>& lst, set<string>& st) {
    const string insert_val = "TESTCODE";

    auto vec_it = vec.begin() + vec.size() / 2;
    auto start = high_resolution_clock::now();
    vec.insert(vec_it, insert_val);
    auto end = high_resolution_clock::now();
    long long vec_time = duration_cast<nanoseconds>(end - start).count();

    auto lst_it = lst.begin();
    advance(lst_it, lst.size() / 2);
    start = high_resolution_clock::now();
    lst.insert(lst_it, insert_val);
    end = high_resolution_clock::now();
    long long lst_time = duration_cast<nanoseconds>(end - start).count();

    start = high_resolution_clock::now();
    st.insert(insert_val);
    end = high_resolution_clock::now();
    long long st_time = duration_cast<nanoseconds>(end - start).count();

    return {"Insert", vec_time, lst_time, st_time};
}

TimingResult runDeleteTest(vector<string>& vec, list<string>& lst, set<string>& st) {
    auto vec_it = vec.begin() + vec.size() / 2;
    auto start = high_resolution_clock::now();
    vec.erase(vec_it);
    auto end = high_resolution_clock::now();
    long long vec_time = duration_cast<nanoseconds>(end - start).count();

    auto lst_it = lst.begin();
    advance(lst_it, lst.size() / 2);
    start = high_resolution_clock::now();
    lst.erase(lst_it);
    auto end2 = high_resolution_clock::now();
    long long lst_time = duration_cast<nanoseconds>(end2 - start).count();

    auto st_it = st.begin();
    advance(st_it, st.size() / 2);
    start = high_resolution_clock::now();
    st.erase(st_it);
    auto end3 = high_resolution_clock::now();
    long long st_time = duration_cast<nanoseconds>(end3 - start).count();

    return {"Delete", vec_time, lst_time, st_time};
}

//clear current run
void clearCurrent() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            resultsData[CURRENT][i][j] = 0;
        }
    }
}

//add current results into totals
void accumulateResults() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            if (resultsData[CURRENT][i][j] == -1)
                resultsData[TOTALS][i][j] = -1;
            else if (resultsData[TOTALS][i][j] != -1)
                resultsData[TOTALS][i][j] += resultsData[CURRENT][i][j];
        }
    }
}

//print average
void printAverage() {
    string ops[4] = {"Read", "Sort", "Insert", "Delete"};

    cout << "Number of simulations: " << NUM_SIMULATIONS << endl;
    cout << right << setw(12) << "Operation"
         << setw(10) << "Vector"
         << setw(10) << "List"
         << setw(10) << "Set" << endl;

    for (int i = 0; i < 4; i++) {
        cout << right << setw(12) << ops[i];

        for (int j = 0; j < 3; j++) {
            if (resultsData[TOTALS][i][j] == -1)
                cout << setw(10) << "-1";
            else
                cout << setw(10) << (resultsData[TOTALS][i][j] / NUM_SIMULATIONS);
        }

        cout << endl;
    }
}


int main() {
    const string data_file = "codes.txt";

    //run 15 times
    for (int sim = 0; sim < NUM_SIMULATIONS; sim++) {
        clearCurrent();
        TimingResult read_res = runReadTest(data_file);

        //store read result
        resultsData[CURRENT][READ_OP][VECTOR_DS] = read_res.vector_time;
        resultsData[CURRENT][READ_OP][LIST_DS]   = read_res.list_time;
        resultsData[CURRENT][READ_OP][SET_DS]    = read_res.set_time;

        vector<string> vec;
        list<string> lst;
        set<string> st;
        string code;

        ifstream fin(data_file);
        while (fin >> code) {
            vec.push_back(code);
            lst.push_back(code);
            st.insert(code);
        }
        fin.close();

        TimingResult sort_res = runSortTest(vec, lst, st);

        //store result
        resultsData[CURRENT][SORT_OP][VECTOR_DS] = sort_res.vector_time;
        resultsData[CURRENT][SORT_OP][LIST_DS]   = sort_res.list_time;
        resultsData[CURRENT][SORT_OP][SET_DS]    = sort_res.set_time;

        TimingResult insert_res = runInsertTest(vec, lst, st);

        resultsData[CURRENT][INSERT_OP][VECTOR_DS] = insert_res.vector_time;
        resultsData[CURRENT][INSERT_OP][LIST_DS]   = insert_res.list_time;
        resultsData[CURRENT][INSERT_OP][SET_DS]    = insert_res.set_time;

        TimingResult delete_res = runDeleteTest(vec, lst, st);

        resultsData[CURRENT][DELETE_OP][VECTOR_DS] = delete_res.vector_time;
        resultsData[CURRENT][DELETE_OP][LIST_DS]   = delete_res.list_time;
        resultsData[CURRENT][DELETE_OP][SET_DS]    = delete_res.set_time;

        //accumulate
        accumulateResults();
    }

    printAverage();
    return 0;
}