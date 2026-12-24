package structures

// Stack uses the last element as the top.
type Stack struct {
	items []string
}

func NewStack() *Stack {
	return &Stack{items: make([]string, 0)}
}

func (s *Stack) Push(value string) {
	s.items = append(s.items, value)
}

func (s *Stack) Pop() (string, error) {
	if len(s.items) == 0 {
		return "", ErrEmpty
	}
	last := len(s.items) - 1
	value := s.items[last]
	s.items = s.items[:last]
	return value, nil
}

func (s *Stack) Peek() (string, error) {
	if len(s.items) == 0 {
		return "", ErrEmpty
	}
	return s.items[len(s.items)-1], nil
}

func (s *Stack) Values() []string {
	result := make([]string, len(s.items))
	for i := range s.items {
		result[len(s.items)-1-i] = s.items[i]
	}
	return result
}

func (s *Stack) Len() int {
	return len(s.items)
}

func (s *Stack) Clear() {
	s.items = s.items[:0]
}
