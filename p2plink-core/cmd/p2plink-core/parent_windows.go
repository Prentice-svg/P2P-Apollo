//go:build windows

package main

import (
	"context"
	"time"

	"golang.org/x/sys/windows"
)

// watchParentPID monitors the host Apollo process handle on Windows and triggers
// graceful shutdown immediately if Apollo exits or is terminated.
func watchParentPID(pid int, cancel context.CancelFunc) {
	h, err := windows.OpenProcess(windows.SYNCHRONIZE, false, uint32(pid))
	if err != nil {
		// Fallback polling if OpenProcess is denied across privilege boundaries
		for {
			time.Sleep(3 * time.Second)
			if p, oerr := windows.OpenProcess(windows.PROCESS_QUERY_LIMITED_INFORMATION, false, uint32(pid)); oerr == nil {
				var code uint32
				_ = windows.GetExitCodeProcess(p, &code)
				_ = windows.CloseHandle(p)
				if code != 259 { // STILL_ACTIVE
					cancel()
					return
				}
			}
		}
	}
	defer windows.CloseHandle(h)
	_, _ = windows.WaitForSingleObject(h, windows.INFINITE)
	cancel()
}
