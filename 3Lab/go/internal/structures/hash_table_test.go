package structures

import (
	"strconv"
	"testing"

	"github.com/stretchr/testify/require"
)

func TestHashTable(t *testing.T) {
	table := NewHashTable(1)
	require.Zero(t, table.Len())
	require.Equal(t, 1, table.BucketCount())
	_, found := table.Get("a")
	require.False(t, found)
	require.False(t, table.Delete("a"))

	table.Insert("a", "one")
	table.Insert("b", "two")
	table.Insert("a", "updated")
	require.Equal(t, 2, table.Len())
	require.Greater(t, table.BucketCount(), 1)
	value, found := table.Get("a")
	require.True(t, found)
	require.Equal(t, "updated", value)
	value, found = table.Get("b")
	require.True(t, found)
	require.Equal(t, "two", value)
	require.True(t, table.Contains("a"))
	require.False(t, table.Contains("missing"))

	entries := table.Entries()
	require.Len(t, entries, 2)
	require.Equal(t, "a", entries[0].Key)
	require.Equal(t, "b", entries[1].Key)
	require.True(t, table.Delete("a"))
	require.False(t, table.Delete("a"))
	require.Equal(t, 1, table.Len())

	for i := 0; i < 100; i++ {
		table.Insert("key"+strconv.Itoa(i), strconv.Itoa(i))
	}
	require.Equal(t, 101, table.Len())
	for i := 0; i < 100; i++ {
		value, found = table.Get("key" + strconv.Itoa(i))
		require.True(t, found)
		require.Equal(t, strconv.Itoa(i), value)
	}
	table.Clear()
	require.Zero(t, table.Len())
	require.Empty(t, table.Entries())

	zeroBuckets := NewHashTable(0)
	zeroBuckets.Insert("x", "y")
	value, found = zeroBuckets.Get("x")
	require.True(t, found)
	require.Equal(t, "y", value)
	negativeBuckets := NewHashTable(-1)
	require.Equal(t, 16, negativeBuckets.BucketCount())
}
