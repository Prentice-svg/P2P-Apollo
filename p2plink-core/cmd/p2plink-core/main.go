// Command p2plink-core is the headless, zero-tray P2P sidecar embedded inside P2P·Apollo.
// It is managed directly by the Apollo host process (started alongside Apollo, shut down
// automatically on signal or if the parent Apollo process exits) and exposes its loopback
// JSON API exclusively on 127.0.0.1:19877 for Apollo's authenticated HTTPS reverse proxy.
package main

import (
	"context"
	"flag"
	"log"
	"os"
	"os/signal"
	"syscall"
	"time"

	"github.com/prentice/p2p-remote-link/core/config"
	"github.com/prentice/p2p-remote-link/core/webui"
)

func main() {
	stateDir := flag.String("state-dir", config.DefaultStateDir(), "P2P 状态与密钥存放目录")
	listenAddr := flag.String("listen", "127.0.0.1:19877", "仅限本机回环的 API 监听地址")
	autoHost := flag.Bool("auto-host", true, "首次启动时自动开启免密被控并生成扫码二维码")
	parentPID := flag.Int("parent-pid", 0, "宿主 Apollo 进程 PID（宿主退出时自动退出）")
	flag.Parse()

	_ = os.MkdirAll(*stateDir, 0o700)

	app := webui.NewUnifiedApp(*stateDir, *listenAddr)
	if *autoHost {
		app.EnableStandaloneHostIfFirstRun()
	}

	ctx, cancel := context.WithCancel(context.Background())
	defer cancel()

	if err := app.Start(ctx); err != nil {
		log.Fatalf("[p2plink-core] start failed: %v", err)
	}
	log.Printf("[p2plink-core] headless sidecar active on %s (state=%s)", *listenAddr, *stateDir)

	if *parentPID > 0 {
		go watchParentPID(*parentPID, cancel)
	}

	sigCh := make(chan os.Signal, 2)
	signal.Notify(sigCh, os.Interrupt, syscall.SIGTERM)

	select {
	case <-sigCh:
	case <-ctx.Done():
	}

	app.Stop()
	time.Sleep(150 * time.Millisecond)
}
