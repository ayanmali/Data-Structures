#pragma once
#include <iostream>
#include <array>
#include <optional>
#include <cassert>

template <typename K, size_t U>
struct SparseSet;

template <size_t U>
struct SparseSet<size_t, U> {
	std::array<size_t, U> sparse;
	std::array<size_t, U> dense;
	size_t n{0};

	void insert(size_t k) {
		sparse[k] = n;
		dense[n] = k;
		++n;
	}

	bool contains(size_t k) {
		return k < U && sparse[k] < n && dense[sparse[k]] == k;
	}

	void clear() {
		n = 0;
	}

	void erase(size_t k) {
		if (n < 1) return;
		size_t end = dense[n-1];
		size_t i = sparse[k];
		dense[sparse[k]] = end;
		sparse[end] = i;
		--n;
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

template <typename K, size_t U>
struct SparseSet {
	std::array<size_t, U> sparse;
	std::array<size_t, U> dense;
	std::array<K, U> data;
	size_t n{0};

	void insert(size_t k, const K& key) {
		if (k >= U) return;
		sparse[k] = n;
		dense[n] = k;
		data[n] = key;
		++n;
	}

	void insert(size_t k, K&& key) {
		if (k >= U) return;
		sparse[k] = n;
		dense[n] = k;
		data[n] = std::forward<K>(key);
		++n;
	}

	bool contains(size_t k, const K& key) {
		return k < U && sparse[k] < n && dense[sparse[k]] == k && data[sparse[k]] == key;
	}

	bool contains(size_t k, const K& key, auto&& eq) {
		return k < U && sparse[k] < n && dense[sparse[k]] == k && eq(data[sparse[k]], key);
	}

	std::optional<K&> get(size_t k) {
		if (k < U && dense[sparse[k]] == k) {
			return data[sparse[k]];
		}
		return {};
	}

	void clear() {
		n = 0;
	}

	void erase(size_t k) {
		if (n < 1) return;
		size_t dense_end = dense[n-1];
		K& data_end = data[n-1];
		size_t i = sparse[k];
		dense[sparse[k]] = dense_end;
		data[sparse[k]] = data_end;
		sparse[dense_end] = i;
		--n;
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

	void print_data() {
		for (auto& x : data) {
			std::cout << x << ", ";
		}
		std::cout << "\n";
	}
};

// Tests
int main() {
	std::cout << "Testing sparse set\n";
	SparseSet<std::string, 10> s{};

	s.insert(1, "hello");
	assert(s.contains(1, "hello"));
	assert(!s.contains(2, "hello"));
	//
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
