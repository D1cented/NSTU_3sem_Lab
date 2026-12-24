package structures

type dNode struct {
	value string
	prev  *dNode
	next  *dNode
}

// DoublyLinkedList stores nodes in both directions.
type DoublyLinkedList struct {
	head *dNode
	tail *dNode
	size int
}

func NewDoublyList() *DoublyLinkedList {
	return &DoublyLinkedList{}
}

func (l *DoublyLinkedList) unlink(node *dNode) {
	if node.prev != nil {
		node.prev.next = node.next
	} else {
		l.head = node.next
	}
	if node.next != nil {
		node.next.prev = node.prev
	} else {
		l.tail = node.prev
	}
	node.prev = nil
	node.next = nil
	l.size--
}

func (l *DoublyLinkedList) PushHead(value string) {
	node := &dNode{value: value, next: l.head}
	if l.head != nil {
		l.head.prev = node
	} else {
		l.tail = node
	}
	l.head = node
	l.size++
}

func (l *DoublyLinkedList) PushTail(value string) {
	node := &dNode{value: value, prev: l.tail}
	if l.tail != nil {
		l.tail.next = node
	} else {
		l.head = node
	}
	l.tail = node
	l.size++
}

func (l *DoublyLinkedList) AddAfter(target, value string) error {
	current := l.head
	for current != nil && current.value != target {
		current = current.next
	}
	if current == nil {
		return ErrNotFound
	}
	node := &dNode{value: value, prev: current, next: current.next}
	if current.next != nil {
		current.next.prev = node
	} else {
		l.tail = node
	}
	current.next = node
	l.size++
	return nil
}

func (l *DoublyLinkedList) AddBefore(target, value string) error {
	current := l.head
	for current != nil && current.value != target {
		current = current.next
	}
	if current == nil {
		return ErrNotFound
	}
	node := &dNode{value: value, prev: current.prev, next: current}
	if current.prev != nil {
		current.prev.next = node
	} else {
		l.head = node
	}
	current.prev = node
	l.size++
	return nil
}

func (l *DoublyLinkedList) DelHead() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	value := l.head.value
	l.unlink(l.head)
	return value, nil
}

func (l *DoublyLinkedList) DelTail() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	value := l.tail.value
	l.unlink(l.tail)
	return value, nil
}

func (l *DoublyLinkedList) DelVal(value string) error {
	current := l.head
	for current != nil && current.value != value {
		current = current.next
	}
	if current == nil {
		return ErrNotFound
	}
	l.unlink(current)
	return nil
}

func (l *DoublyLinkedList) DelAfter(target string) error {
	current := l.head
	for current != nil && current.value != target {
		current = current.next
	}
	if current == nil || current.next == nil {
		return ErrNotFound
	}
	victim := current.next
	l.unlink(victim)
	return nil
}

func (l *DoublyLinkedList) DelBefore(target string) error {
	current := l.head
	for current != nil && current.value != target {
		current = current.next
	}
	if current == nil || current.prev == nil {
		return ErrNotFound
	}
	victim := current.prev
	l.unlink(victim)
	return nil
}

func (l *DoublyLinkedList) Get(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", ErrIndex
	}
	current := l.head
	for i := 0; i < index; i++ {
		current = current.next
	}
	return current.value, nil
}

func (l *DoublyLinkedList) Search(value string) int {
	index := 0
	for current := l.head; current != nil; current = current.next {
		if current.value == value {
			return index
		}
		index++
	}
	return -1
}

func (l *DoublyLinkedList) Values() []string {
	result := make([]string, 0, l.size)
	for current := l.head; current != nil; current = current.next {
		result = append(result, current.value)
	}
	return result
}

func (l *DoublyLinkedList) ValuesReverse() []string {
	result := make([]string, 0, l.size)
	for current := l.tail; current != nil; current = current.prev {
		result = append(result, current.value)
	}
	return result
}

func (l *DoublyLinkedList) Len() int {
	return l.size
}

func (l *DoublyLinkedList) Clear() {
	l.head = nil
	l.tail = nil
	l.size = 0
}
