package structures

import (
	"strconv"
	"testing"
)

func BenchmarkArrayPushBack(b *testing.B) {
	for i := 0; i < b.N; i++ {
		array := NewArray()
		for j := 0; j < 100; j++ {
			array.PushBack(strconv.Itoa(j))
		}
	}
}

func BenchmarkSinglyListPushTail(b *testing.B) {
	for i := 0; i < b.N; i++ {
		list := NewSinglyList()
		for j := 0; j < 100; j++ {
			list.PushTail(strconv.Itoa(j))
		}
	}
}

func BenchmarkDoublyListPushTail(b *testing.B) {
	for i := 0; i < b.N; i++ {
		list := NewDoublyList()
		for j := 0; j < 100; j++ {
			list.PushTail(strconv.Itoa(j))
		}
	}
}

func BenchmarkHashTableInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		table := NewHashTable()
		for j := 0; j < 100; j++ {
			table.Insert("key"+strconv.Itoa(j), strconv.Itoa(j))
		}
	}
}

func BenchmarkTreeInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		tree := NewCompleteBinaryTree()
		for j := 0; j < 100; j++ {
			tree.Insert(strconv.Itoa(j))
		}
	}
}

func BenchmarkStackPushPop(b *testing.B) {
	for i := 0; i < b.N; i++ {
		stack := NewStack()
		for j := 0; j < 100; j++ {
			stack.Push(strconv.Itoa(j))
		}
		for stack.Len() > 0 {
			_, _ = stack.Pop()
		}
	}
}

func BenchmarkQueuePushPop(b *testing.B) {
	for i := 0; i < b.N; i++ {
		queue := NewQueue()
		for j := 0; j < 100; j++ {
			queue.Push(strconv.Itoa(j))
		}
		for queue.Len() > 0 {
			_, _ = queue.Pop()
		}
	}
}
