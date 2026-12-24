package structures

import (
	"testing"

	"github.com/stretchr/testify/require"
)

func TestStack(t *testing.T) {
	stack := NewStack()
	_, err := stack.Peek()
	require.ErrorIs(t, err, ErrEmpty)
	_, err = stack.Pop()
	require.ErrorIs(t, err, ErrEmpty)
	stack.Push("bottom")
	stack.Push("middle")
	stack.Push("top")
	require.Equal(t, []string{"top", "middle", "bottom"}, stack.Values())
	require.Equal(t, 3, stack.Len())
	value, err := stack.Peek()
	require.NoError(t, err)
	require.Equal(t, "top", value)
	for _, expected := range []string{"top", "middle", "bottom"} {
		value, err = stack.Pop()
		require.NoError(t, err)
		require.Equal(t, expected, value)
	}
	require.Zero(t, stack.Len())
	stack.Push("new")
	stack.Clear()
	require.Zero(t, stack.Len())
}

func TestQueue(t *testing.T) {
	queue := NewQueue()
	_, err := queue.Peek()
	require.ErrorIs(t, err, ErrEmpty)
	_, err = queue.Pop()
	require.ErrorIs(t, err, ErrEmpty)
	queue.Push("first")
	queue.Push("second")
	queue.Push("third")
	require.Equal(t, []string{"first", "second", "third"}, queue.Values())
	require.Equal(t, 3, queue.Len())
	value, err := queue.Peek()
	require.NoError(t, err)
	require.Equal(t, "first", value)
	for _, expected := range []string{"first", "second", "third"} {
		value, err = queue.Pop()
		require.NoError(t, err)
		require.Equal(t, expected, value)
	}
	require.Zero(t, queue.Len())
	queue.Push("new")
	queue.Clear()
	require.Zero(t, queue.Len())
}
