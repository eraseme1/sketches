*Read this in other languages: [Русский](#russian-version).*

# Streaming Algorithms
## Algorithms

### Cardinality Estimation
**[KMV / Theta Sketch](02-distinct/distinct/sketch/distinct.h)**  
Estimates the number of unique elements in a stream. Stores `k` minimum hash values, the estimate is calculated as `(k−1) / max`. Error rate ≈ `1/√k`.

### Frequent Items
**[Misra-Gries](03-frequent-items/misra_gries/sketch/misra_gries.h)**  
Finds elements occurring more than `n/k` times. Maintains a dictionary of `k` counters; decrements all counters upon overflow. Supports serialization/deserialization.

**[Count-Min Sketch](03-frequent-items/count_min/sketch/count_min.h)**  
Estimates the frequency of any element with a guaranteed overestimation. Uses `d` hash functions × `w` counters; the estimate is the minimum across the rows.

**[Sticky Sampling](03-frequent-items/sticky_sampling/sketch/sticky_sampling.h)**  
Probabilistic algorithm for frequent items with specified precision `ε`, allowable error `δ`, and threshold `s`. The sampling rate doubles according to a schedule.

### Quantiles
**[Munro-Paterson](04-quantiles/munro_paterson/sketch/munro_paterson.h)**  
ε-approximate quantiles in a single pass. Multi-level structure: buffers of size `k` are sorted and merged across levels. Supports `Finalize()` and querying the `k`-th element by range.

### Sampling
**[Reservoir Sampling](05-sampling/reservoir_sampling/sketch/reservoir_sampling.h)**  
Uniform random sampling of `k` elements from a stream of arbitrary length (Vitter's algorithm). Supports serialization.

### Moment Estimation
**[Second Moment Sketch](06-moments/second_moment/sketch/second_moment.h)**  
Estimates the second frequency moment using the AMS method. Utilizes a random ±1 hash function based on Fmix64, an accumulator `cnt`, and the estimate is `cnt²`.

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

## Tests

```bash
cd build && ctest --output-on-failure
```

Or run a specific test:
```bash
./build/test_distinct
./build/test_count_min
./build/test_misra_gries
./build/test_sticky_sampling
./build/test_munro_paterson
./build/test_reservoir_sampling
./build/test_second_moment
```

---

<a id="russian-version"></a>
# Потоковые алгоритмы (Русский)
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