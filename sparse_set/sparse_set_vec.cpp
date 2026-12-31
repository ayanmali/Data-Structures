#include <iostream>
#include <vector>
#include <optional>
#include <cassert>
#include <algorithm>

template <typename K>
struct SparseSetVec;

template <>
struct SparseSetVec<size_t> {
	std::vector<size_t> sparse = std::vector<size_t>(2);
	std::vector<size_t> dense = std::vector<size_t>(2);
	size_t n{0};

	void insert(size_t k) {
		if (k >= sparse.size()) {
			sparse.resize(std::max(k+1, static_cast<size_t>(sparse.size() + sparse.size()*0.5)));
		}
		if (n >= dense.size()) {
			dense.resize(n+1);
		}
		sparse[k] = n;
		dense[n] = k;
		++n;
	}

	bool contains(size_t k) {
		return k < sparse.size() && sparse[k] < n && dense[sparse[k]] == k;
	}

	void clear() {
		n = 0;
	}

	void erase(size_t k) {
		if (n < 1 || !contains(k)) return;
		size_t end = dense[n-1];
		size_t i = sparse[k];
		dense[sparse[k]] = end;
		sparse[end] = i;
		--n;
	}

	void print_dense() {
		for (const auto x : dense) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}

	void print_sparse() {
		for (const auto x : sparse) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}
};

template <typename K>
struct SparseSetVec {
	std::vector<size_t> sparse = std::vector<size_t>(2);
	std::vector<size_t> dense = std::vector<size_t>(2);
	std::vector<K> data = std::vector<K>(2);
	size_t n{0};

	void insert(size_t k, const K& key) {
		if (k >= sparse.size()) {
			sparse.resize(std::max(k+1, static_cast<size_t>(sparse.size() + sparse.size()*0.5)));
		}
		if (n >= dense.size()) {
			dense.resize(n+1);
			data.resize(n+1);
		}
		sparse[k] = n;
		dense[n] = k;
		data[n] = key;
		++n;
	}

	void insert(size_t k, K&& key) {
		if (k >= sparse.size()) {
			sparse.resize(std::max(k+1, static_cast<size_t>(sparse.size() + sparse.size()*0.5)));
		}
		if (n >= dense.size()) {
			dense.resize(n+1);
			data.resize(n+1);
		}
		sparse[k] = n;
		dense[n] = k;
		data[n] = std::forward<K>(key);
		++n;
	}

	bool contains(size_t k, const K& key) {
		return k < sparse.size() && sparse[k] < n && dense[sparse[k]] == k && data[sparse[k]] == key;
	}

	bool contains(size_t k, const K& key, auto&& eq) {	
		return k < sparse.size() && sparse[k] < n && dense[sparse[k]] == k && eq(data[sparse[k]], key);
	}

	std::optional<K&> get(size_t k) {
		if (k < sparse.size() && dense[sparse[k]] == k) {
			return data[sparse[k]];
		}
		return {};
	}

	void clear() {
		n = 0;
	}

	void erase(size_t k, const K& key) {
		if (n < 1 || !contains(k, key)) return;
		size_t dense_end = dense[n-1];
		K& data_end = data[n-1];
		size_t i = sparse[k];
		dense[sparse[k]] = dense_end;
		data[sparse[k]] = data_end;
		sparse[dense_end] = i;
		--n;
	}

	void print_dense() {
		for (const auto x : dense) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}

	void print_sparse() {
		for (const auto x : sparse) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}

	void print_data() {
		for (const auto& x : data) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}
};

void test1() {
	std::cout << "Test 1 \n";
	SparseSetVec<std::string> s{};

	s.insert(1, "hello");
	assert(s.contains(1, "hello"));
	assert(!s.contains(1, "hhello"));
	assert(!s.contains(2, "hello"));
	
	s.insert(9, "world");
	s.insert(3, "string");
	s.insert(7, "test");

	std::cout << "Dense:\n";
	s.print_dense();
	std::cout << "Sparse:\n";
	s.print_sparse();
	std::cout << "Data:\n";
	s.print_data();

	assert(s.contains(3, "string"));
	assert(s.contains(9, "world"));
	assert(s.contains(7, "test"));

	s.insert(0, "c++");
	assert(s.contains(0, "c++"));

	s.clear();
	s.insert(5, "cooked");
	assert(s.contains(5, "cooked"));

	std::cout << "tests pass\n";
}

void test2() {
	std::cout << "Test 2 \n";
	SparseSetVec<std::string> s{};

	s.insert(3, "hello");
	s.insert(7, "world");

	s.erase(4, "str");
	assert(s.n == 2);
	s.erase(4, "hello");
	assert(s.n == 2);
	s.erase(3, "hhello");
	assert(s.n == 2);
	s.erase(3, "hello");
	assert(s.n == 1);

	assert(s.dense[s.n] == 7);
	assert(s.data[s.n] == "world");
}

// Tests
int main() {
	test1();
	test2();
}


