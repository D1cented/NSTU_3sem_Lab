package structures

import (
	"testing"

	"github.com/stretchr/testify/require"
)

func TestDynamicArray(t *testing.T) {
	array := NewArray()
	require.Zero(t, array.Len())
	_, err := array.Get(-1)
	require.ErrorIs(t, err, ErrIndex)
	require.Error(t, array.Insert(-1, "x"))
	require.Error(t, array.Insert(1, "x"))
	require.Error(t, array.Delete(0))
	require.Error(t, array.Set(0, "x"))

	for i := 0; i < 5; i++ {
		array.PushBack(string(rune('a' + i)))
	}
	require.Equal(t, []string{"a", "b", "c", "d", "e"}, array.Values())
	require.NoError(t, array.Insert(0, "start"))
	require.NoError(t, array.Insert(3, "middle"))
	require.NoError(t, array.Insert(array.Len(), "end"))
	require.NoError(t, array.Set(1, "changed"))
	value, err := array.Get(1)
	require.NoError(t, err)
	require.Equal(t, "changed", value)
	require.NoError(t, array.Delete(1))

	values := array.Values()
	values[0] = "outside"
	require.NotEqual(t, "outside", array.Values()[0])
	array.Clear()
	require.Zero(t, array.Len())
	require.Empty(t, array.Values())
}
