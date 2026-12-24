package structures

type treeNode struct {
	value string
	left  *treeNode
	right *treeNode
}

// CompleteBinaryTree inserts values into the first free place by levels.
type CompleteBinaryTree struct {
	root *treeNode
	size int
}

func NewCompleteBinaryTree() *CompleteBinaryTree {
	return &CompleteBinaryTree{}
}

func (t *CompleteBinaryTree) Insert(value string) {
	node := &treeNode{value: value}
	if t.root == nil {
		t.root = node
		t.size = 1
		return
	}
	pending := []*treeNode{t.root}
	for len(pending) > 0 {
		current := pending[0]
		pending = pending[1:]
		if current.left == nil {
			current.left = node
			t.size++
			return
		}
		pending = append(pending, current.left)
		if current.right == nil {
			current.right = node
			t.size++
			return
		}
		pending = append(pending, current.right)
	}
}

func (t *CompleteBinaryTree) Search(value string) bool {
	if t.root == nil {
		return false
	}
	pending := []*treeNode{t.root}
	for len(pending) > 0 {
		current := pending[0]
		pending = pending[1:]
		if current.value == value {
			return true
		}
		if current.left != nil {
			pending = append(pending, current.left)
		}
		if current.right != nil {
			pending = append(pending, current.right)
		}
	}
	return false
}

func (t *CompleteBinaryTree) IsComplete() bool {
	if t.root == nil {
		return true
	}
	pending := []*treeNode{t.root}
	foundGap := false
	for len(pending) > 0 {
		current := pending[0]
		pending = pending[1:]
		if current.left != nil {
			if foundGap {
				return false
			}
			pending = append(pending, current.left)
		} else {
			foundGap = true
		}
		if current.right != nil {
			if foundGap {
				return false
			}
			pending = append(pending, current.right)
		} else {
			foundGap = true
		}
	}
	return true
}

func (t *CompleteBinaryTree) LevelOrder() []string {
	result := make([]string, 0, t.size)
	if t.root == nil {
		return result
	}
	pending := []*treeNode{t.root}
	for len(pending) > 0 {
		current := pending[0]
		pending = pending[1:]
		result = append(result, current.value)
		if current.left != nil {
			pending = append(pending, current.left)
		}
		if current.right != nil {
			pending = append(pending, current.right)
		}
	}
	return result
}

func inOrderNode(node *treeNode, result *[]string) {
	if node == nil {
		return
	}
	inOrderNode(node.left, result)
	*result = append(*result, node.value)
	inOrderNode(node.right, result)
}

func preOrderNode(node *treeNode, result *[]string) {
	if node == nil {
		return
	}
	*result = append(*result, node.value)
	preOrderNode(node.left, result)
	preOrderNode(node.right, result)
}

func (t *CompleteBinaryTree) InOrder() []string {
	result := make([]string, 0, t.size)
	inOrderNode(t.root, &result)
	return result
}

func (t *CompleteBinaryTree) PreOrder() []string {
	result := make([]string, 0, t.size)
	preOrderNode(t.root, &result)
	return result
}

func (t *CompleteBinaryTree) Len() int {
	return t.size
}

func (t *CompleteBinaryTree) Clear() {
	t.root = nil
	t.size = 0
}
