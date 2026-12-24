package structures

import (
	"testing"

	"github.com/stretchr/testify/require"
)

func TestCompleteBinaryTree(t *testing.T) {
	tree := NewCompleteBinaryTree()
	require.Zero(t, tree.Len())
	require.True(t, tree.IsComplete())
	require.False(t, tree.Search("A"))
	require.Empty(t, tree.LevelOrder())
	require.Empty(t, tree.InOrder())
	require.Empty(t, tree.PreOrder())

	for _, value := range []string{"A", "B", "C", "D", "E", "F", "G"} {
		tree.Insert(value)
	}
	require.Equal(t, 7, tree.Len())
	require.Equal(t, []string{"A", "B", "C", "D", "E", "F", "G"}, tree.LevelOrder())
	require.Equal(t, []string{"D", "B", "E", "A", "F", "C", "G"}, tree.InOrder())
	require.Equal(t, []string{"A", "B", "D", "E", "C", "F", "G"}, tree.PreOrder())
	require.True(t, tree.Search("E"))
	require.False(t, tree.Search("Z"))
	require.True(t, tree.IsComplete())
	tree.Clear()
	require.Zero(t, tree.Len())
	require.Empty(t, tree.LevelOrder())
}

func TestCompleteCheckerFindsGaps(t *testing.T) {
	rightOnly := &CompleteBinaryTree{root: &treeNode{value: "root", right: &treeNode{value: "bad"}}}
	require.False(t, rightOnly.IsComplete())

	gapBeforeChild := &CompleteBinaryTree{root: &treeNode{
		value: "root",
		left:  &treeNode{value: "a", left: &treeNode{value: "b"}},
	}}
	require.False(t, gapBeforeChild.IsComplete())
}
