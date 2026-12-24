package main

import (
	"bytes"
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/require"
)

func TestRunDemoAndShow(t *testing.T) {
	path := filepath.Join(t.TempDir(), "demo.txt")
	var output bytes.Buffer
	require.NoError(t, run([]string{"demo", path}, &output))
	require.Contains(t, output.String(), "Singly list")
	require.Contains(t, output.String(), "Tree (level order)")

	output.Reset()
	require.NoError(t, run([]string{"show", path}, &output))
	require.Contains(t, output.String(), "Hash table")
	require.Contains(t, output.String(), "two words")
}

func TestRunErrors(t *testing.T) {
	var output bytes.Buffer
	require.Error(t, run(nil, &output))
	require.Error(t, run([]string{"unknown", "file"}, &output))
	require.Error(t, run([]string{"show", filepath.Join(t.TempDir(), "missing")}, &output))
}
