<template>
    <div class="card p-2 p2p-client-card">
        <div class="card-body">
            <div class="d-flex align-items-center justify-content-between flex-wrap gap-2 mb-2">
                <div>
                    <h2 class="mb-1"><i class="fas fa-mobile-screen-button me-2" style="color:#7c3aed;"></i>配套客户端（P2P·月光 全端生态）</h2>
                    <p class="text-secondary mb-0">
                        专为 <strong>P2P·阿波罗</strong> 深度定制的多端客户端：内置 Tailcat P2P 打洞、成都 200M 自建中继、原生扫码秒连与多主机自动映射。
                    </p>
                </div>
                <a class="btn btn-sm btn-outline-primary" href="https://derp.prentice.top/hub" target="_blank">
                    <i class="fas fa-cloud-arrow-down me-1"></i> 打开私有设备门户
                </a>
            </div>

            <div class="row g-3 align-items-center mt-2">
                <!-- Left: Multi-platform download buttons -->
                <div class="col-lg-8">
                    <div class="row g-2">
                        <div v-for="item in clients" :key="item.name" class="col-sm-6">
                            <a :href="item.link" target="_blank" class="p2p-dl-tile text-decoration-none d-flex align-items-center gap-3 p-3 h-100" :class="{ featured: item.featured }">
                                <div class="p2p-dl-icon" :class="item.badgeClass">
                                    <i :class="item.icon"></i>
                                </div>
                                <div style="min-width:0;">
                                    <div class="fw-bold d-flex align-items-center gap-1 flex-wrap">
                                        <span>{{ item.platform }}</span>
                                        <span class="badge" :class="item.featured ? 'bg-primary' : 'bg-secondary'">{{ item.name }}</span>
                                    </div>
                                    <div class="small text-secondary mt-1">{{ item.desc }}</div>
                                </div>
                            </a>
                        </div>
                    </div>

                    <div class="small text-secondary mt-3">
                        <i class="fas fa-circle-info me-1"></i>
                        手机安装 <strong>P2P·月光</strong> 后，打开本页顶部 <a href="./p2p">P2P 远程</a> 用手机扫一扫即可免配置直连；同样完全兼容原版 Moonlight 客户端。
                    </div>
                </div>

                <!-- Right: Scannable Android APK Download QR -->
                <div class="col-lg-4">
                    <div class="p2p-apk-qr-box text-center p-3">
                        <img :src="apkQrUrl" alt="扫码下载 P2P·月光 安卓版" class="p2p-apk-qr-img" @click="zoomOpen = true" title="点击放大二维码" />
                        <div class="fw-bold mt-2">手机扫码直接下载 APK</div>
                        <div class="small text-secondary mt-1">成都 200M 满速直链 · 无需密码</div>
                        <a href="https://derp.prentice.top/hub/releases/P2PLink-Moonlight-Android.apk" target="_blank" class="btn btn-sm btn-primary mt-2" style="background:#7c3aed;border-color:#7c3aed;">
                            <i class="fab fa-android me-1"></i> 直接下载 P2P·月光.apk
                        </a>
                    </div>
                </div>
            </div>
        </div>
    </div>

    <!-- Zoom QR Modal -->
    <div v-if="zoomOpen" class="p2p-qr-mask" @click="zoomOpen = false">
        <div class="p2p-qr-dialog text-center" @click.stop>
            <div class="d-flex justify-content-between align-items-center mb-3">
                <h5 class="mb-0 fw-bold">手机扫码下载「P2P·月光」安卓版</h5>
                <button class="btn-close" @click="zoomOpen = false"></button>
            </div>
            <img :src="apkQrUrl" alt="P2P·月光 APK 下载二维码" style="width:280px;height:280px;max-width:100%;background:#fff;padding:14px;border-radius:16px;image-rendering:pixelated;" />
            <div class="small text-secondary mt-3">微信 / 浏览器扫一扫即可高速下载安装（支持自建服务器自动更新）</div>
        </div>
    </div>
</template>

<style scoped>
    .p2p-client-card {
        border-radius: 16px;
    }
    .p2p-dl-tile {
        border-radius: 14px;
        border: 1px solid var(--bs-border-color);
        background: var(--bs-tertiary-bg);
        color: var(--bs-body-color);
        transition: border-color 0.16s ease, transform 0.16s ease;
    }
    .p2p-dl-tile:hover {
        border-color: #7c3aed;
        transform: translateY(-2px);
    }
    .p2p-dl-tile.featured {
        border-color: rgba(124, 58, 237, 0.45);
        background: linear-gradient(135deg, rgba(124, 58, 237, 0.12), rgba(66, 214, 155, 0.06));
    }
    .p2p-dl-icon {
        width: 44px;
        height: 44px;
        border-radius: 12px;
        display: flex;
        align-items: center;
        justify-content: center;
        font-size: 20px;
        flex-shrink: 0;
    }
    .p2p-dl-icon.android { background: rgba(66, 214, 155, 0.18); color: #10b981; }
    .p2p-dl-icon.win { background: rgba(59, 130, 246, 0.18); color: #3b82f6; }
    .p2p-dl-icon.mac { background: rgba(168, 85, 247, 0.18); color: #8b5cf6; }
    .p2p-dl-icon.gh { background: rgba(148, 163, 184, 0.2); color: var(--bs-body-color); }
    .p2p-apk-qr-box {
        border-radius: 16px;
        border: 1px dashed rgba(124, 58, 237, 0.45);
        background: rgba(124, 58, 237, 0.06);
    }
    .p2p-apk-qr-img {
        width: 168px;
        height: 168px;
        background: #ffffff;
        padding: 10px;
        border-radius: 14px;
        box-shadow: 0 8px 20px rgba(0, 0, 0, 0.18);
        image-rendering: pixelated;
        cursor: zoom-in;
        transition: transform 0.15s ease;
    }
    .p2p-apk-qr-img:hover {
        transform: scale(1.04);
    }
    .p2p-qr-mask {
        position: fixed;
        inset: 0;
        background: rgba(5, 7, 17, 0.72);
        backdrop-filter: blur(6px);
        z-index: 2000;
        display: flex;
        align-items: center;
        justify-content: center;
        padding: 16px;
    }
    .p2p-qr-dialog {
        width: 100%;
        max-width: 380px;
        border-radius: 18px;
        padding: 22px;
        background: var(--bs-body-bg);
        border: 1px solid rgba(124, 58, 237, 0.45);
        box-shadow: 0 24px 60px rgba(0, 0, 0, 0.45);
    }
</style>

<script setup>
    import { ref } from 'vue'
    import apkQrUrl from './qr-android-apk.png'

    const zoomOpen = ref(false)

    const clients = [
        {
            platform: 'Android',
            name: 'P2P·月光（推荐）',
            desc: '星紫融合界面 + 原生扫码秒连 + 成都直连更新',
            icon: 'fa-brands fa-android',
            badgeClass: 'android',
            featured: true,
            link: 'https://derp.prentice.top/hub/releases/P2PLink-Moonlight-Android.apk'
        },
        {
            platform: 'Windows',
            name: 'P2P·阿波罗',
            desc: '单安装包集成虚拟屏 + P2P 双向多主机控制',
            icon: 'fa-brands fa-windows',
            badgeClass: 'win',
            featured: false,
            link: 'https://github.com/Prentice-svg/P2P-Apollo/releases/latest'
        },
        {
            platform: 'macOS',
            name: 'Apple Silicon / Intel',
            desc: '支持 Mac mini M4 与 MacBook 双向远程直连',
            icon: 'fa-brands fa-apple',
            badgeClass: 'mac',
            featured: false,
            link: 'https://derp.prentice.top/hub'
        },
        {
            platform: '开源仓库',
            name: 'P2P·月光 Android',
            desc: '查看安卓融合版源码与 GitHub Actions 构建记录',
            icon: 'fa-brands fa-github',
            badgeClass: 'gh',
            featured: false,
            link: 'https://github.com/Prentice-svg/moonlight-android'
        }
    ]
</script>
