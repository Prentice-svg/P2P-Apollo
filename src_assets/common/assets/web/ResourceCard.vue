<template>
    <div class="card p-2 mt-4" style="border-radius:16px;">
        <div class="card-body">
            <h2><i class="fas fa-compass me-2 text-primary"></i>常用入口与开源仓库</h2>
            <p class="text-secondary mt-2">快速访问你的私有设备中心、P2P·阿波罗发布页与安卓客户端仓库。</p>
            <div class="d-flex flex-wrap gap-2 mt-3">
                <a class="btn btn-primary" style="background:#7c3aed;border-color:#7c3aed;" href="./p2p">
                    <i class="fas fa-fw fa-qrcode me-1"></i> P2P 扫码与设备管理
                </a>
                <a class="btn btn-outline-primary" href="https://derp.prentice.top/hub" target="_blank">
                    <i class="fas fa-fw fa-cloud me-1"></i> 私有设备门户 (derp.prentice.top/hub)
                </a>
                <a class="btn btn-outline-secondary" href="https://github.com/Prentice-svg/P2P-Apollo" target="_blank">
                    <i class="fab fa-fw fa-github me-1"></i> P2P-Apollo 仓库
                </a>
                <a class="btn btn-outline-secondary" href="https://github.com/Prentice-svg/moonlight-android" target="_blank">
                    <i class="fab fa-fw fa-github me-1"></i> P2P·月光 Android 仓库
                </a>
            </div>
        </div>
    </div>
    <!-- Legal -->
    <div class="card p-2 mt-4" style="border-radius:16px;">
        <div class="card-body">
            <h2>{{ $t('resource_card.legal') }}</h2>
            <p class="text-secondary mt-2">基于开源项目 ClassicOldSong/Apollo 与 LizardByte/Sunshine 二次开发，遵循 GPL-3.0 开源许可协议。</p>
            <div class="d-flex flex-wrap gap-2 mt-2">
                <a class="btn btn-sm btn-outline-danger" href="https://github.com/Prentice-svg/P2P-Apollo/blob/main/LICENSE" target="_blank">
                    <i class="fas fa-fw fa-file-alt me-1"></i> {{ $t('resource_card.license') }}
                </a>
                <a class="btn btn-sm btn-outline-danger" href="https://github.com/Prentice-svg/P2P-Apollo/blob/main/NOTICE" target="_blank">
                    <i class="fas fa-fw fa-exclamation me-1"></i> {{ $t('resource_card.third_party_notice') }}
                </a>
            </div>
        </div>
    </div>
</template>
