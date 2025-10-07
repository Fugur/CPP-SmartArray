#pragma once
#include <iostream>

template<typename T>
class SmartArray
{
private:
	T* data;
	size_t size;
	size_t capacity;

public:
	SmartArray() : data(nullptr), size(0), capacity(0){	}
	SmartArray(size_t _size) : data(nullptr), size(0), capacity(0) {
		if (_size != 0) {
			reserve(_size);
			size = _size;
		}
	}

	// конструктор копированием SmartArray a2(a1)
	SmartArray(const SmartArray& other) : data(nullptr), size(0), capacity(0) {
		if (other.size > 0) {
			reserve(other.capacity);
			size = other.size;
			for (size_t i = 0; i < other.size; i++) {
				data[i] = other.data[i];
			}
		}
	}

	// конструктор перемещением SmartArray a2(std::move(a1))
	SmartArray(SmartArray&& other) noexcept : data(other.data), size(other.size), capacity(other.capacity) {
		other.data = nullptr;
		other.size = 0;
		other.capacity = 0;
	}

	//деструктор
	~SmartArray() {
		delete[] data;
	}

	// оператор присваивания копированием
	SmartArray& operator=(const SmartArray& other) {
		if (this != &other) {
			SmartArray temp(other);
			swap(*this, temp);
		}
		return *this;
	}

	// оператор присваивания перемещением
	SmartArray& operator=(SmartArray&& other) noexcept {
		if (this != &other) {
			delete[] data;

			data = other.data;
			size = other.size;
			capacity = other.capacity;

			other.data = nullptr;
			other.size = 0;
			other.capacity = 0;
		}
		return *this;
	}
	
	T& operator[](size_t _index) {
		return data[_index];
	}
	const T& operator[](size_t _index) const {
		return data[_index];
	}

	friend void swap(SmartArray& first, SmartArray& second) noexcept {
		using std::swap;
		swap(first.data, second.data);
		swap(first.size, second.size);
		swap(first.capacity, second.capacity);
	}

	void reserve(size_t _capacity) {
		if (_capacity <= capacity) return; // проверка: не уменьшаем ли мы длину блока?

		T* new_data = new T[_capacity]; //Указатель но блок памяти с новым размером

		if (data) {
			for (size_t i = 0; i < size; i++) {
				new_data[i] = std::move(data[i]); // перемещение старых элементов из старого блока памяти в новый
			}
			delete[] data; // Стирание всего старого блока
		}

		data = new_data; // запись в поле указателя на начало нового блока.
		capacity = _capacity; // запись в поле длины нового блока
	}

	template<typename U>
	void push_back(U&& _value) {
		if (size >= capacity) {
			reserve(capacity == 0 ? 1 : capacity * 2);
		}
		data[size] = std::forward<U>(_value);
		size++;
	}

	size_t getSize() const { return size; }
	size_t getCapacity() const { return capacity; }
	bool empty() const { return size == 0; }
};

