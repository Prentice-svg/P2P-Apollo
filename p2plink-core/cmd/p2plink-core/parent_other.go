//go:build !windows

package main

import (
	"context"
	"os"
	"syscall"
	"time"
)

func watchParentPID(pid int, cancel context.CancelFunc) {
	for {
		time.Sleep(2 * time.Second)
		p, err := os.FindProcess(pid)
		if err != nil || p.Signal(syscall.Signal(0)) != nil {
			cancel()
			return
		}
	}
}
