#pragma once
#include <iostream>
#include <stdexcept>
#include <utility>

template <typename Key, typename Value>
class Map {
	struct Node {
		Key key;
		Value value;
		Node* next;
	};

	Node* head = nullptr;
	Node* tail = nullptr;

	void append(const Key& key, const Value& value) {
		Node* node = new Node{key, value, nullptr};
		if (head == nullptr) {
			head = node;
		} else {
			tail->next = node;
		}
		tail = node;
	}

public:
	Map() {}

	Map(const Map& other) : Map() {
		for (Node* n = other.head; n != nullptr; n = n->next) {
			append(n->key, n->value);
		}
	}

	~Map() {
		while (head != nullptr) {
			Node* next = head->next;
			delete head;
			head = next;
		}
	}

	Map& operator=(const Map& other) {
		Map copy(other);
		std::swap(head, copy.head);
		std::swap(tail, copy.tail);
		return *this;
	}

	void add(const Key& key, const Value& value) {
		if (find(key) != nullptr) {
			throw std::invalid_argument("key already exists in the map");
		}
		append(key, value);
	}

	Value* find(const Key& key) {
		for (Node* n = head; n != nullptr; n = n->next) {
			if (n->key == key) {
				return &n->value;
			}
		}
		return nullptr;
	}

	friend std::ostream& operator<<(std::ostream& out, const Map& m) {
		for (Node* n = m.head; n != nullptr; n = n->next) {
			out << n->key << ": " << n->value << '\n';
		}
		return out;
	}
};
