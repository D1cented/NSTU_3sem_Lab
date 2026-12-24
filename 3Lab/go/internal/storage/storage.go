package storage

import (
	"encoding/json"
	"os"

	"lr3/internal/structures"
)

// Database groups all structures used by the demo program.
type Database struct {
	Array      *structures.DynamicArray
	SinglyList *structures.SinglyLinkedList
	DoublyList *structures.DoublyLinkedList
	Stack      *structures.Stack
	Queue      *structures.Queue
	HashTable  *structures.HashTable
	Tree       *structures.CompleteBinaryTree
}

func NewDatabase() *Database {
	return &Database{
		Array:      structures.NewArray(),
		SinglyList: structures.NewSinglyList(),
		DoublyList: structures.NewDoublyList(),
		Stack:      structures.NewStack(),
		Queue:      structures.NewQueue(),
		HashTable:  structures.NewHashTable(),
		Tree:       structures.NewCompleteBinaryTree(),
	}
}

func (db *Database) FillDemo() {
	db.Array.Clear()
	db.SinglyList.Clear()
	db.DoublyList.Clear()
	db.Stack.Clear()
	db.Queue.Clear()
	db.HashTable.Clear()
	db.Tree.Clear()

	db.Array.PushBack("alpha")
	db.Array.PushBack("two words")
	db.Array.PushBack("")

	db.SinglyList.PushTail("one")
	db.SinglyList.PushTail("two")
	db.SinglyList.PushTail("three")

	db.DoublyList.PushTail("left")
	db.DoublyList.PushTail("middle")
	db.DoublyList.PushTail("right")

	db.Stack.Push("bottom")
	db.Stack.Push("top")

	db.Queue.Push("first")
	db.Queue.Push("second")

	db.HashTable.Insert("name", "Semyon")
	db.HashTable.Insert("city", "Novosibirsk")

	for _, value := range []string{"A", "B", "C", "D", "E", "F", "G"} {
		db.Tree.Insert(value)
	}
}

type diskData struct {
	Array      []string           `json:"array"`
	SinglyList []string           `json:"singly_list"`
	DoublyList []string           `json:"doubly_list"`
	Stack      []string           `json:"stack"`
	Queue      []string           `json:"queue"`
	HashTable  []structures.Entry `json:"hash_table"`
	Tree       []string           `json:"tree"`
}

// SaveText writes a human-readable JSON file.
func (db *Database) SaveText(path string) error {
	data := diskData{
		Array:      db.Array.Values(),
		SinglyList: db.SinglyList.Values(),
		DoublyList: db.DoublyList.Values(),
		Stack:      db.Stack.Values(),
		Queue:      db.Queue.Values(),
		HashTable:  db.HashTable.Entries(),
		Tree:       db.Tree.LevelOrder(),
	}
	content, err := json.MarshalIndent(data, "", "  ")
	if err != nil {
		return err
	}
	content = append(content, '\n')
	return os.WriteFile(path, content, 0644)
}

// LoadText restores a database from the JSON text format.
func LoadText(path string) (*Database, error) {
	content, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	var data diskData
	if err := json.Unmarshal(content, &data); err != nil {
		return nil, err
	}

	db := NewDatabase()
	for _, value := range data.Array {
		db.Array.PushBack(value)
	}
	for _, value := range data.SinglyList {
		db.SinglyList.PushTail(value)
	}
	for _, value := range data.DoublyList {
		db.DoublyList.PushTail(value)
	}
	// The file stores the stack from top to bottom.
	for i := len(data.Stack) - 1; i >= 0; i-- {
		db.Stack.Push(data.Stack[i])
	}
	for _, value := range data.Queue {
		db.Queue.Push(value)
	}
	for _, entry := range data.HashTable {
		db.HashTable.Insert(entry.Key, entry.Value)
	}
	for _, value := range data.Tree {
		db.Tree.Insert(value)
	}
	return db, nil
}
