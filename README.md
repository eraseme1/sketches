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