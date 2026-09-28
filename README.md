#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <string>
#include <thread>
#include <algorithm>

void fillRandom(std::vector<short>& v) {
    for (auto& x : v) x = static_cast<short>(rand() % 201 - 100);
}

void printVector(const std::vector<short>& v) {
    std::cout << "[ ";
    for (auto x : v) std::cout << x << " ";
    std::cout << "]\n";
}

void bubbleSort(std::vector<short>& v) {
    size_t n = v.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        bool sw = false;
        for (size_t j = 0; j + 1 < n - i; ++j)
            if (v[j] > v[j + 1]) { std::swap(v[j], v[j + 1]); sw = true; }
        if (!sw) break;
    }
}

size_t partition(std::vector<short>& v, size_t lo, size_t hi) {
    short pivot = v[hi];
    size_t i = lo;
    for (size_t j = lo; j < hi; ++j)
        if (v[j] <= pivot) std::swap(v[i++], v[j]);
    std::swap(v[i], v[hi]);
    return i;
}

void quickSortRec(std::vector<short>& v, size_t lo, size_t hi) {
    if (lo >= hi) return;
    size_t p = partition(v, lo, hi);
    if (p > lo) quickSortRec(v, lo, p - 1);
    if (p < hi) quickSortRec(v, p + 1, hi);
}

void quickSort(std::vector<short>& v) {
    if (!v.empty()) quickSortRec(v, 0, v.size() - 1);
}

void myMerging(std::vector<short>& v, size_t start, size_t finish) {
    size_t mid = start + (finish - start) / 2;
    std::vector<short> buf(v.begin() + start, v.begin() + mid + 1);
    size_t l = 0, r = mid + 1, i = start;
    while (l < buf.size() && r <= finish)
        v[i++] = (buf[l] <= v[r]) ? buf[l++] : v[r++];
    while (l < buf.size()) v[i++] = buf[l++];
}

void multithreadSort(std::vector<short>& v) {
    size_t n = v.size();
    if (n < 2) return;
    const unsigned T = 2;
    size_t chunk = n / T;
    std::vector<std::thread> th;
    for (unsigned t = 0; t < T; ++t) {
        size_t begin = t * chunk;
        size_t end = (t == T - 1) ? n - 1 : begin + chunk - 1;
        th.emplace_back(quickSortRec, std::ref(v), begin, end);
    }
    for (auto& x : th) x.join();
    myMerging(v, 0, n - 1);
}

void measureTime(void (*f)(std::vector<short>&),
    std::vector<short>& v,
    const std::string& msg) {
    clock_t s = clock();
    f(v);
    clock_t e = clock();
    std::cout << msg << ": " << (e - s) / 1000.0 << " сек\n";

}

bool isSame(const std::vector<short>& a, const std::vector<short>& b) {
    if (a.size() != b.size()) return false;
    bool same = true;
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i] != b[i]) { same = false; std::cout << "diff @" << i << "\n"; break; }
    std::cout << (same ? "OK: одинаковые\n" : "FAIL: разные\n");
    return same;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned>(time(nullptr)));

    std::vector<short> small(10);
    fillRandom(small);
    std::cout << "Исходный: "; printVector(small);

    auto b = small, q = small;
    bubbleSort(b); quickSort(q);
    std::cout << "Bubble: "; printVector(b);
    std::cout << "Quick:  "; printVector(q);
    isSame(b, q);

    const size_t SIZE = 50000;
    std::vector<short> base(SIZE);
    fillRandom(base);

    auto vB = base, vQ = base, vM = base, etalon = base;
    std::sort(etalon.begin(), etalon.end());

    measureTime(bubbleSort, vB, "Bubble 50000");
    measureTime(quickSort, vQ, "Quick 50000");
    measureTime(multithreadSort, vM, "Multi(2) 50000");

    isSame(vB, etalon);
    isSame(vQ, etalon);
    isSame(vM, etalon);
    return 0;
}





#include <iostream>
#include <vector>
void myMerging(std::vector<short>& vect, size_t start, size_t finish) {
	std::vector<short>buffer;
	size_t left_index = start, right_index = start + ((finish - start) / 2);
	for (int i = 0; i < finish; i++) {
		if (i < ((finish - start) / 2)) buffer.push_back(vect.at(i));
		if (!buffer.empty()) {
			if (vect.at(right_index) <= buffer.at(0)) {
				vect.at(i) = vect.at(right_index);
				if (right_index < vect.size() - 1) right_index++;
				else vect.at(right_index) = buffer.back();
			}
			else {
				vect.at(i) = buffer.front();
				buffer.erase(buffer.begin());
			}
		}
	}
}

Вы получите вектор, состоящий из двух отсортированных половин. Это некорректный результат, так как половины надо объединить между собой. У автора на разработку алгоритма «слияния» ушла неделя. Так что, пожалуй, я просто поделюсь кодом функции с вами на прямую








