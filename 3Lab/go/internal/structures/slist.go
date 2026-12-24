package structures

type sNode struct {
	value string
	next  *sNode
}

// SinglyLinkedList stores nodes in one direction.
type SinglyLinkedList struct {
	head *sNode
	tail *sNode
	size int
}

func NewSinglyList() *SinglyLinkedList {
	return &SinglyLinkedList{}
}

func (l *SinglyLinkedList) PushHead(value string) {
	node := &sNode{value: value, next: l.head}
	l.head = node
	if l.tail == nil {
		l.tail = node
	}
	l.size++
}

func (l *SinglyLinkedList) PushTail(value string) {
	node := &sNode{value: value}
	if l.tail == nil {
		l.head = node
		l.tail = node
	} else {
		l.tail.next = node
		l.tail = node
	}
	l.size++
}

func (l *SinglyLinkedList) AddAfter(target, value string) error {
	current := l.head
	for current != nil && current.value != target {
		current = current.next
	}
	if current == nil {
		return ErrNotFound
	}
	node := &sNode{value: value, next: current.next}
	current.next = node
	if current == l.tail {
		l.tail = node
	}
	l.size++
	return nil
}

func (l *SinglyLinkedList) AddBefore(target, value string) error {
	if l.head == nil {
		return ErrNotFound
	}
	if l.head.value == target {
		l.PushHead(value)
		return nil
	}
	previous := l.head
	for previous.next != nil && previous.next.value != target {
		previous = previous.next
	}
	if previous.next == nil {
		return ErrNotFound
	}
	node := &sNode{value: value, next: previous.next}
	previous.next = node
	if node.next == nil {
		l.tail = node
	}
	l.size++
	return nil
}

func (l *SinglyLinkedList) DelHead() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	value := l.head.value
	l.head = l.head.next
	l.size--
	if l.head == nil {
		l.tail = nil
	}
	return value, nil
}

func (l *SinglyLinkedList) DelTail() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	if l.head == l.tail {
		return l.DelHead()
	}
	previous := l.head
	for previous.next != l.tail {
		previous = previous.next
	}
	value := l.tail.value
	previous.next = nil
	l.tail = previous
	l.size--
	return value, nil
}

func (l *SinglyLinkedList) DelVal(value string) error {
	if l.head == nil {
		return ErrEmpty
	}
	if l.head.value == value {
		_, err := l.DelHead()
		return err
	}
	previous := l.head
	for previous.next != nil && previous.next.value != value {
		previous = previous.next
	}
	if previous.next == nil {
		return ErrNotFound
	}
	victim := previous.next
	previous.next = victim.next
	if victim == l.tail {
		l.tail = previous
	}
	l.size--
	return nil
}

func (l *SinglyLinkedList) DelAfter(target string) error {
	current := l.head
	for current != nil && current.value != target {
		current = current.next
	}
	if current == nil || current.next == nil {
		return ErrNotFound
	}
	victim := current.next
	current.next = victim.next
	if victim == l.tail {
		l.tail = current
	}
	l.size--
	return nil
}

func (l *SinglyLinkedList) Get(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", ErrIndex
	}
	current := l.head
	for i := 0; i < index; i++ {
		current = current.next
	}
	return current.value, nil
}

func (l *SinglyLinkedList) Search(value string) int {
	index := 0
	for current := l.head; current != nil; current = current.next {
		if current.value == value {
			return index
		}
		index++
	}
	return -1
}

func (l *SinglyLinkedList) Values() []string {
	result := make([]string, 0, l.size)
	for current := l.head; current != nil; current = current.next {
		result = append(result, current.value)
	}
	return result
}

func (l *SinglyLinkedList) Len() int {
	return l.size
}

func (l *SinglyLinkedList) Clear() {
	l.head = nil
	l.tail = nil
	l.size = 0
}
