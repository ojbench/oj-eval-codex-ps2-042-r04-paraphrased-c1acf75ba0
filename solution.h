#ifndef SPEEDCIRCULARLIST_H
#define SPEEDCIRCULARLIST_H

#include <map>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr int s_prime = 31;

inline int log2(int x) {
	int ans = 0;
	while (x != 1) {
		x /= 2;
		++ans;
	}
	return ans;
}

template<typename T, int b_prime>
class SpeedCircularLinkedList {
public:
    struct Node {
		std::map<std::string, T> kv_map;
        int bound = 0;
        Node* next = nullptr;
        Node** fast_search_list = nullptr;
        int index = -1;

		Node(int node_bound, int fast_search_list_size)
			: bound(node_bound) {
			fast_search_list = new Node*[fast_search_list_size]();
		}

		~Node() {
			delete[] fast_search_list;
		}
    };

private:
	Node* head = nullptr;
	int fast_search_list_size = 0;
	int list_size = 0;

	static int GetHashCode(std::string str) {
		long long ans = 0;
		for (auto& ch : str) {
			ans = (ans * s_prime + ch) % b_prime;
		}
		return static_cast<int>((ans + b_prime) % b_prime);
	}

	void BuildFastSearchList() {
		if (head == nullptr || fast_search_list_size == 0) {
			return;
		}
		std::vector<Node*> nodes;
		nodes.reserve(list_size);
		Node* current = head;
		for (int i = 0; i < list_size; ++i) {
			nodes.push_back(current);
			current = current->next;
		}
		for (int i = 0; i < list_size; ++i) {
			nodes[i]->index = i;
			nodes[i]->fast_search_list[0] = (i + 1 < list_size) ? nodes[i + 1] : nullptr;
		}
		for (int step = 1; step < fast_search_list_size; ++step) {
			for (int i = 0; i < list_size; ++i) {
				Node* previous = nodes[i]->fast_search_list[step - 1];
				nodes[i]->fast_search_list[step] = previous ? previous->fast_search_list[step - 1] : nullptr;
			}
		}
	}

	Node* LocateNode(int code) const {
		if (code <= head->bound) {
			return head;
		}
		Node* current = head;
		for (int step = fast_search_list_size - 1; step >= 0; --step) {
			Node* candidate = current->fast_search_list[step];
			if (candidate != nullptr && candidate->bound < code) {
				current = candidate;
			}
		}
		return current->next;
	}

public:
    explicit SpeedCircularLinkedList(std::vector<int> node_bounds) {
		list_size = static_cast<int>(node_bounds.size());
		fast_search_list_size = list_size == 0 ? 0 : log2(list_size) + 1;
		std::vector<Node*> nodes;
		nodes.reserve(list_size);
		for (int bound : node_bounds) {
			nodes.push_back(new Node(bound, fast_search_list_size));
		}
		for (int i = 0; i < list_size; ++i) {
			nodes[i]->next = nodes[(i + 1) % list_size];
		}
		head = list_size > 0 ? nodes[0] : nullptr;
		BuildFastSearchList();
    }

    ~SpeedCircularLinkedList() {
		if (head == nullptr) {
			return;
		}
		Node* current = head;
		for (int i = 0; i < list_size; ++i) {
			Node* next_node = current->next;
			delete current;
			current = next_node;
		}
		head = nullptr;
		list_size = 0;
		fast_search_list_size = 0;
    }

	int size() const {
		return list_size;
	}

	void put(std::string str, T value) {
	    int code = GetHashCode(str);
		Node* target = LocateNode(code);
		target->kv_map[std::move(str)] = std::move(value);
    }

	T get(std::string str) {
	    int code = GetHashCode(str);
		Node* target = LocateNode(code);
		auto it = target->kv_map.find(str);
		if (it == target->kv_map.end()) {
			return T();
		}
		return it->second;
    }

    void print() {
		if (head == nullptr) {
			return;
		}
		Node* current = head;
		for (int i = 0; i < list_size; ++i) {
			std::cout << "[Node] Bound = " << current->bound << ", kv_map_size = " << current->kv_map.size() << '\n';
			current = current->next;
		}
    }
};

#endif //SPEEDCIRCULARLIST_H
