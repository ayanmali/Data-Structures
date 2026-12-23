#include <iostream>
#include <array>
#include <cassert>

template <typename K, int U>
struct SparseSet {
	std::array<int, U> sparse;
	std::array<K, U> dense;
	int n{0};

	// SparseSet() = default;

	void insert(K k) {
		dense[n] = k;
		sparse[k] = n;
		++n;
	}

	bool contains(K k) {
		return k < sparse.size() && dense[sparse[k]] == k;
	}

	void clear() {
		n = 0;
	}

	void print_dense() {
		for (auto x : dense) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}

	void print_sparse() {
		for (auto x : sparse) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}
};

// Tests
int main() {
	std::cout << "Testing sparse set\n";
	SparseSet<int, 100> s{};

	s.insert(3);
	assert(s.contains(3));

	s.insert(9);
	s.insert(27);
	s.insert(95);

	std::cout << "Dense:\n";
	s.print_dense();
	std::cout << "Sparse:\n";
	s.print_sparse();

	assert(s.contains(27));
	assert(s.contains(9));
	assert(s.contains(95));

	s.insert(0);
	assert(s.contains(0));

	s.clear();
	s.insert(5);
	assert(s.contains(5));

	std::cout << "tests pass\n";
}
