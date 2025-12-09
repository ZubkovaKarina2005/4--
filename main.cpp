#include <iostream>
#include <algorithm>
#include <stdexcept>

using namespace std;
class DynamicArray {
protected:
    int* data;      // Указатель на данные
    int size;       // Размер массива
    
public:
    // Конструктор с размером массива
    DynamicArray(int arraySize) : size(arraySize) {
        if (size <= 0) {
            throw invalid_argument("Размер массива должен быть положительным");
        }
        data = new int[size];
        // Инициализируем нулями
        for (int i = 0; i < size; i++) {
            data[i] = 0;
        }
    }
    
    // Конструктор копирования (Задание 2)
    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    
    // Деструктор
    virtual ~DynamicArray() {
        delete[] data;
    }
    
    // Функция вывода всех значений массива
    void print() const {
        cout << "Массив [" << size << "]: ";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << endl;
    }
    
    // Сеттер с проверками (Задание 1)
    void setValue(int index, int value) {
        // Проверка выхода за границы массива
        if (index < 0 || index >= size) {
            throw out_of_range("Индекс выходит за границы массива");
        }
        // Проверка значения на принадлежность к промежутку [-100, 100]
        if (value < -100 || value > 100) {
            throw out_of_range("Значение должно быть в диапазоне [-100, 100]");
        }
        data[index] = value;
    }
    
    // Геттер с проверкой границ (Задание 1)
    int getValue(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }
    
    // Операция добавления значения в конец (Задание 3)
    void append(int value) {
        // Проверка значения
        if (value < -100 || value > 100) {
            throw out_of_range("Значение должно быть в диапазоне [-100, 100]");
        }
        
        // Создаем новый массив на 1 элемент больше
        int newSize = size + 1;
        int* newData = new int[newSize];
        
        // Копируем старые данные
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        
        // Добавляем новое значение
        newData[size] = value;
        
        // Освобождаем старую память и обновляем указатель
        delete[] data;
        data = newData;
        size = newSize;
    }
    
    // Операция сложения массивов (Задание 4)
    DynamicArray add(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            int sum = val1 + val2;
            
            // Проверяем, чтобы сумма была в допустимом диапазоне
            if (sum < -100) sum = -100;
            if (sum > 100) sum = 100;
            
            result.setValue(i, sum);
        }
        
        return result;
    }
    
    // Операция вычитания массивов (Задание 4)
    DynamicArray subtract(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            int diff = val1 - val2;
            
            // Проверяем, чтобы разность была в допустимом диапазоне
            if (diff < -100) diff = -100;
            if (diff > 100) diff = 100;
            
            result.setValue(i, diff);
        }
        
        return result;
    }
    
    // Получение размера массива
    int getSize() const {
        return size;
    }
};

// ==================== НАСЛЕДОВАННЫЙ КЛАСС С ДОПОЛНИТЕЛЬНЫМИ МЕТОДАМИ ====================
class EnhancedArray : public DynamicArray {
public:
    // Конструкторы
    EnhancedArray(int size) : DynamicArray(size) {}
    
    EnhancedArray(const DynamicArray& other) : DynamicArray(other) {}
    
    // Вычисление среднего значения
    double calculateAverage() const {
        if (size == 0) {
            return 0.0;
        }
        
        double sum = 0.0;
        for (int i = 0; i < size; i++) {
            sum += data[i];
        }
        return sum / size;
    }
    
    // Вычисление медианного значения
    double calculateMedian() const {
        if (size == 0) {
            return 0.0;
        }
        
        // Создаем копию массива для сортировки
        int* sortedData = new int[size];
        for (int i = 0; i < size; i++) {
            sortedData[i] = data[i];
        }
        
        // Сортируем копию
        sort(sortedData, sortedData + size);
        
        double median;
        if (size % 2 == 0) {
            // Для четного количества элементов - среднее двух центральных
            int mid1 = size / 2 - 1;
            int mid2 = size / 2;
            median = (static_cast<double>(sortedData[mid1]) + static_cast<double>(sortedData[mid2])) / 2.0;
        } else {
            // Для нечетного количества элементов - центральный элемент
            int mid = size / 2;
            median = static_cast<double>(sortedData[mid]);
        }
        
        delete[] sortedData;
        return median;
    }
    
    // Возврат наименьшего элемента
    int findMin() const {
        if (size == 0) {
            throw runtime_error("Массив пуст");
        }
        
        int minVal = data[0];
        for (int i = 1; i < size; i++) {
            if (data[i] < minVal) {
                minVal = data[i];
            }
        }
        return minVal;
    }
    
    // Возврат наибольшего элемента
    int findMax() const {
        if (size == 0) {
            throw runtime_error("Массив пуст");
        }
        
        int maxVal = data[0];
        for (int i = 1; i < size; i++) {
            if (data[i] > maxVal) {
                maxVal = data[i];
            }
        }
        return maxVal;
    }
    
    // Дополнительный метод: сортировка массива
    void sortArray() {
        sort(data, data + size);
    }
    
    // Дополнительный метод: поиск элемента
    bool contains(int value) const {
        for (int i = 0; i < size; i++) {
            if (data[i] == value) {
                return true;
            }
        }
        return false;
    }
    
    // Дополнительный метод: подсчет частоты значения
    int countOccurrences(int value) const {
        int count = 0;
        for (int i = 0; i < size; i++) {
            if (data[i] == value) {
                count++;
            }
        }
        return count;
    }
};

// ==================== ФУНКЦИЯ ДЛЯ ТЕСТИРОВАНИЯ ====================
void testEnhancedArray() {
    cout << "=== ТЕСТИРОВАНИЕ EnhancedArray ===" << endl << endl;
    
    // 1. Создание массива
    cout << "1. Создание массива из 5 элементов:" << endl;
    EnhancedArray arr1(5);
    arr1.setValue(0, 10);
    arr1.setValue(1, -20);
    arr1.setValue(2, 30);
    arr1.setValue(3, 40);
    arr1.setValue(4, 50);
    arr1.print();
    
    // 2. Тестирование новых методов
    cout << "\n2. Тестирование новых методов:" << endl;
    cout << "   Среднее значение: " << arr1.calculateAverage() << endl;
    cout << "   Медианное значение: " << arr1.calculateMedian() << endl;
    cout << "   Наименьший элемент: " << arr1.findMin() << endl;
    cout << "   Наибольший элемент: " << arr1.findMax() << endl;
    
    // 3. Добавление элементов
    cout << "\n3. Добавление элементов в конец:" << endl;
    arr1.append(60);
    arr1.append(-90);
    cout << "   После добавления 60 и -90:" << endl;
    arr1.print();
    
    // 4. Создание второго массива
    cout << "\n4. Создание второго массива:" << endl;
    EnhancedArray arr2(3);
    arr2.setValue(0, 5);
    arr2.setValue(1, 15);
    arr2.setValue(2, 25);
    arr2.print();
    
    // 5. Сложение массивов
    cout << "\n5. Сложение массивов:" << endl;
    EnhancedArray sumArray = arr1.add(arr2);
    sumArray.print();
    
    // 6. Вычитание массивов
    cout << "\n6. Вычитание массивов:" << endl;
    EnhancedArray diffArray = arr1.subtract(arr2);
    diffArray.print();
    
    // 7. Сортировка
    cout << "\n7. Сортировка первого массива:" << endl;
    arr1.sortArray();
    arr1.print();
    cout << "   Новая медиана: " << arr1.calculateMedian() << endl;
    
    // 8. Поиск элементов
    cout << "\n8. Поиск элементов:" << endl;
    int searchValue = 30;
    cout << "   Содержит ли массив значение " << searchValue << "? "
         << (arr1.contains(searchValue) ? "Да" : "Нет") << endl;
    
    // 9. Подсчет вхождений
    cout << "\n9. Подсчет вхождений:" << endl;
    arr1.append(30);  // Добавим еще одно 30
    cout << "   После добавления еще одного 30:" << endl;
    arr1.print();
    cout << "   Количество вхождений 30: " << arr1.countOccurrences(30) << endl;
    
    // 10. Тестирование граничных значений
    cout << "\n10. Тестирование граничных значений:" << endl;
    try {
        arr1.setValue(0, 150);  // Должно вызвать исключение
    } catch (const out_of_range& e) {
        cout << "   Ошибка при установке значения 150: " << e.what() << endl;
    }
    
    try {
        arr1.setValue(100, 50);  // Должно вызвать исключение
    } catch (const out_of_range& e) {
        cout << "   Ошибка при установке значения по индексу 100: " << e.what() << endl;
    }
    
    try {
        arr1.append(150);  // Должно вызвать исключение
    } catch (const out_of_range& e) {
        cout << "   Ошибка при добавлении значения 150: " << e.what() << endl;
    }
    
    // 11. Тестирование с массивом из одного элемента
    cout << "\n11. Тестирование с массивом из одного элемента:" << endl;
    EnhancedArray singleArr(1);
    singleArr.setValue(0, 42);
    singleArr.print();
    cout << "   Среднее значение: " << singleArr.calculateAverage() << endl;
    cout << "   Медианное значение: " << singleArr.calculateMedian() << endl;
    cout << "   Наименьший элемент: " << singleArr.findMin() << endl;
    cout << "   Наибольший элемент: " << singleArr.findMax() << endl;
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    // Создаем массив
    EnhancedArray myArray(5);
    
    // Заполняем значениями
    myArray.setValue(0, 10);
    myArray.setValue(1, -20);
    myArray.setValue(2, 30);
    myArray.setValue(3, 40);
    myArray.setValue(4, 50);
    
    // Выводим массив
    cout << "Создан массив:" << endl;
    myArray.print();
    
    // Используем новые методы
    cout << "\nРезультаты вычислений:" << endl;
    cout << "Среднее значение: " << myArray.calculateAverage() << endl;
    cout << "Медианное значение: " << myArray.calculateMedian() << endl;
    cout << "Наименьший элемент: " << myArray.findMin() << endl;
    cout << "Наибольший элемент: " << myArray.findMax() << endl;
    
    // Добавляем элемент
    cout << "\nДобавляем элемент 60:" << endl;
    myArray.append(60);
    myArray.print();
    
    // Создаем второй массив для операций
    EnhancedArray anotherArray(3);
    anotherArray.setValue(0, 5);
    anotherArray.setValue(1, 15);
    anotherArray.setValue(2, 25);
    
    cout << "\nВторой массив:" << endl;
    anotherArray.print();
    
    // Сложение массивов
    EnhancedArray sumResult = myArray.add(anotherArray);
    cout << "\nРезультат сложения массивов:" << endl;
    sumResult.print();
    
    // Полное тестирование
    cout << "\n\n";
    testEnhancedArray();
    
    return 0;
}
