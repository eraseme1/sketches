# Потоковые алгоритмы
## Алгоритмы

### Подсчёт различных элементов (cardinality estimation)
**[KMV / Theta Sketch](02-distinct/distinct/sketch/distinct.h)**  
Оценивает количество уникальных элементов в потоке. Хранит `k` минимальных хеш-значений, оценка — `(k−1) / max`. Ошибка ≈ `1/√k`.

### Частые элементы (frequent items)
**[Misra-Gries](03-frequent-items/misra_gries/sketch/misra_gries.h)**  
Находит элементы, встречающиеся чаще `n/k` раз. Поддерживает словарь из `k` счётчиков; при переполнении декрементирует все. Сериализация/десериализация.

**[Count-Min Sketch](03-frequent-items/count_min/sketch/count_min.h)**  
Оценивает частоту любого элемента с гарантированным завышением. `d` хеш-функций × `w` счётчиков; оценка — минимум по строкам.

**[Sticky Sampling](03-frequent-items/sticky_sampling/sketch/sticky_sampling.h)**  
Вероятностный алгоритм для frequent items с заданными параметрами точности `ε`, допустимой ошибкой `δ` и порогом `s`. Частота сэмплирования удваивается по расписанию.

### Квантили (quantiles)
**[Munro-Paterson](04-quantiles/munro_paterson/sketch/munro_paterson.h)**  
ε-приближённые квантили за один проход. Многоуровневая структура: буферы размера `k` сортируются и мерджатся по уровням. Поддерживает `Finalize()` и запрос `k`-го элемента по диапазону.

### Сэмплирование (sampling)
**[Reservoir Sampling](05-sampling/reservoir_sampling/sketch/reservoir_sampling.h)**  
Равномерная случайная выборка `k` элементов из потока произвольной длины (алгоритм Vitter). Сериализация.

### Моменты (moment estimation)
**[Second Moment Sketch](06-moments/second_moment/sketch/second_moment.h)**  
Оценивает второй момент частот методом AMS. Случайная ±1-хеш-функция на основе Fmix64, аккумулятор `cnt`, оценка — `cnt²`.

## Сборка

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

## Тесты

```bash
cd build && ctest --output-on-failure
```

Или запустить конкретный тест:
```bash
./build/test_distinct
./build/test_count_min
./build/test_misra_gries
./build/test_sticky_sampling
./build/test_munro_paterson
./build/test_reservoir_sampling
./build/test_second_moment
```
