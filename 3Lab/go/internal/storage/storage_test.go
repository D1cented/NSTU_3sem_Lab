package storage

import (
	"encoding/json"
	"os"
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/require"
)

func TestTextRoundTrip(t *testing.T) {
	path := filepath.Join(t.TempDir(), "database.txt")
	original := NewDatabase()
	original.FillDemo()
	original.Array.PushBack("string with spaces")
	original.HashTable.Insert("empty", "")
	require.NoError(t, original.SaveText(path))

	content, err := os.ReadFile(path)
	require.NoError(t, err)
	require.True(t, json.Valid(content))

	restored, err := LoadText(path)
	require.NoError(t, err)
	require.Equal(t, original.Array.Values(), restored.Array.Values())
	require.Equal(t, original.SinglyList.Values(), restored.SinglyList.Values())
	require.Equal(t, original.DoublyList.Values(), restored.DoublyList.Values())
	require.Equal(t, original.Stack.Values(), restored.Stack.Values())
	require.Equal(t, original.Queue.Values(), restored.Queue.Values())
	require.Equal(t, original.HashTable.Entries(), restored.HashTable.Entries())
	require.Equal(t, original.Tree.LevelOrder(), restored.Tree.LevelOrder())
}

func TestLoadTextErrorsAndEmptyFile(t *testing.T) {
	_, err := LoadText(filepath.Join(t.TempDir(), "missing.txt"))
	require.Error(t, err)

	path := filepath.Join(t.TempDir(), "broken.txt")
	require.NoError(t, os.WriteFile(path, []byte("not json"), 0644))
	_, err = LoadText(path)
	require.Error(t, err)

	emptyPath := filepath.Join(t.TempDir(), "empty.txt")
	require.NoError(t, os.WriteFile(emptyPath, []byte("{}"), 0644))
	empty, err := LoadText(emptyPath)
	require.NoError(t, err)
	require.Zero(t, empty.Array.Len())
	require.Zero(t, empty.SinglyList.Len())
	require.Zero(t, empty.DoublyList.Len())
	require.Zero(t, empty.Stack.Len())
	require.Zero(t, empty.Queue.Len())
	require.Zero(t, empty.HashTable.Len())
	require.Zero(t, empty.Tree.Len())
}

func TestFillDemoCanBeRepeated(t *testing.T) {
	db := NewDatabase()
	db.FillDemo()
	first := db.Array.Values()
	db.FillDemo()
	require.Equal(t, first, db.Array.Values())
	require.NoError(t, db.SaveText(filepath.Join(t.TempDir(), "demo.txt")))
}
