package structures

import "sort"

// Entry is one key-value pair in a hash table.
type Entry struct {
	Key   string `json:"key"`
	Value string `json:"value"`
}

// HashTable uses separate chaining and FNV-1a.
type HashTable struct {
	buckets [][]Entry
	size    int
}

func NewHashTable(bucketCount ...int) *HashTable {
	count := 16
	if len(bucketCount) > 0 && bucketCount[0] > 0 {
		count = bucketCount[0]
	}
	return &HashTable{buckets: make([][]Entry, count)}
}

func hashKey(key string) uint64 {
	result := uint64(14695981039346656037)
	for i := 0; i < len(key); i++ {
		result ^= uint64(key[i])
		result *= 1099511628211
	}
	return result
}

func (t *HashTable) rehash(newBucketCount int) {
	if newBucketCount < 1 {
		newBucketCount = 1
	}
	newBuckets := make([][]Entry, newBucketCount)
	for _, bucket := range t.buckets {
		for _, entry := range bucket {
			index := int(hashKey(entry.Key) % uint64(newBucketCount))
			newBuckets[index] = append(newBuckets[index], entry)
		}
	}
	t.buckets = newBuckets
}

func (t *HashTable) Insert(key, value string) {
	index := int(hashKey(key) % uint64(len(t.buckets)))
	for i := range t.buckets[index] {
		if t.buckets[index][i].Key == key {
			t.buckets[index][i].Value = value
			return
		}
	}
	if (t.size+1)*4 > len(t.buckets)*3 {
		t.rehash(len(t.buckets) * 2)
		index = int(hashKey(key) % uint64(len(t.buckets)))
	}
	t.buckets[index] = append(t.buckets[index], Entry{Key: key, Value: value})
	t.size++
}

func (t *HashTable) Get(key string) (string, bool) {
	index := int(hashKey(key) % uint64(len(t.buckets)))
	for _, entry := range t.buckets[index] {
		if entry.Key == key {
			return entry.Value, true
		}
	}
	return "", false
}

func (t *HashTable) Delete(key string) bool {
	index := int(hashKey(key) % uint64(len(t.buckets)))
	for i := range t.buckets[index] {
		if t.buckets[index][i].Key == key {
			t.buckets[index] = append(t.buckets[index][:i], t.buckets[index][i+1:]...)
			t.size--
			return true
		}
	}
	return false
}

func (t *HashTable) Contains(key string) bool {
	_, found := t.Get(key)
	return found
}

func (t *HashTable) Len() int {
	return t.size
}

func (t *HashTable) BucketCount() int {
	return len(t.buckets)
}

func (t *HashTable) Entries() []Entry {
	result := make([]Entry, 0, t.size)
	for _, bucket := range t.buckets {
		result = append(result, bucket...)
	}
	sort.Slice(result, func(i, j int) bool {
		if result[i].Key == result[j].Key {
			return result[i].Value < result[j].Value
		}
		return result[i].Key < result[j].Key
	})
	return result
}

func (t *HashTable) Clear() {
	for i := range t.buckets {
		t.buckets[i] = nil
	}
	t.size = 0
}
