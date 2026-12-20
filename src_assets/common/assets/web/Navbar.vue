<template>
  <nav class="navbar navbar-light navbar-expand-lg navbar-background header">
    <div class="container">
      <a class="navbar-brand d-flex align-items-center gap-2" href="./" title="P2P Apollo">
        <img src="/images/logo-apollo-45.png" height="40" alt="P2P Apollo" style="border-radius: 9px;">
        <span class="fw-bold" style="color:#111827;letter-spacing:0.3px;">P2P·阿波罗</span>
      </a>
      <button class="navbar-toggler" type="button" data-bs-toggle="collapse" data-bs-target="#navbarSupportedContent"
              aria-controls="navbarSupportedContent" aria-expanded="false" aria-label="Toggle navigation">
        <span class="navbar-toggler-icon"></span>
      </button>
      <div class="collapse navbar-collapse" id="navbarSupportedContent">
        <ul class="navbar-nav me-auto mb-2 mb-lg-0">
          <li class="nav-item">
            <a class="nav-link" href="./"><i class="fas fa-fw fa-home"></i> {{ $t('navbar.home') }}</a>
          </li>
          <li class="nav-item">
            <a class="nav-link" href="./p2p">
              <i class="fas fa-fw fa-satellite-dish"></i> P2P 远程
              <span v-if="p2pOnline" class="p2p-nav-dot" title="P2P 引擎在线"></span>
            </a>
          </li>
          <li class="nav-item">
            <a class="nav-link" href="./pin"><i class="fas fa-fw fa-unlock"></i> {{ $t('navbar.pin') }}</a>
          </li>
          <li class="nav-item">
            <a class="nav-link" href="./apps"><i class="fas fa-fw fa-stream"></i> {{ $t('navbar.applications') }}</a>
          </li>
          <li class="nav-item">
            <a class="nav-link" href="./config"><i class="fas fa-fw fa-cog"></i> {{ $t('navbar.configuration') }}</a>
          </li>
          <li class="nav-item">
            <a class="nav-link" href="./password"><i class="fas fa-fw fa-user-shield"></i> {{ $t('navbar.password') }}</a>
          </li>
          <li class="nav-item">
            <a class="nav-link" href="./troubleshooting"><i class="fas fa-fw fa-info"></i> {{ $t('navbar.troubleshoot') }}</a>
          </li>
          <li class="nav-item">
            <ThemeToggle/>
          </li>
        </ul>
      </div>
    </div>
  </nav>
</template>

<script>
import ThemeToggle from './ThemeToggle.vue'

export default {
  components: { ThemeToggle },
  data() {
    return {
      p2pOnline: false
    }
  },
  mounted() {
    const path = document.location.pathname.replace(/\/+$/, '') || '/';
    document.querySelectorAll('.navbar-nav a.nav-link').forEach((el) => {
      const href = el.getAttribute('href') || '';
      const target = href === './' ? '/' : href.replace(/^\./, '');
      if (path === target) {
        el.classList.add('active');
      }
    });
    fetch('./api/p2p/app/state')
      .then((r) => r.ok ? r.json() : null)
      .then((st) => {
        if (st && (st.host_enabled || (st.client_hosts && st.client_hosts.length > 0))) {
          this.p2pOnline = true;
        }
      })
      .catch(() => {});
  }
}
</script>

<style>
.navbar-background {
  background: linear-gradient(90deg, #ffc400 0%, #ffad00 100%);
  box-shadow: 0 4px 18px rgba(0, 0, 0, 0.16);
}

.header .nav-link {
  color: rgba(0, 0, 0, .72) !important;
  font-weight: 500;
  border-radius: 8px;
  padding-left: 0.7rem !important;
  padding-right: 0.7rem !important;
  transition: background-color 0.15s ease, color 0.15s ease;
}

.header .nav-link.active {
  color: #111827 !important;
  font-weight: 700;
  background-color: rgba(255, 255, 255, 0.38);
}

.header .nav-link:hover {
  color: #111827 !important;
  background-color: rgba(255, 255, 255, 0.25);
}

.p2p-nav-dot {
  display: inline-block;
  width: 8px;
  height: 8px;
  border-radius: 50%;
  background: #10b981;
  box-shadow: 0 0 0 2px rgba(16, 185, 129, 0.35);
  margin-left: 4px;
  vertical-align: middle;
}

.header .navbar-toggler {
  color: rgba(var(--bs-dark-rgb), .65) !important;
  border: var(--bs-border-width) solid rgba(var(--bs-dark-rgb), 0.15) !important;
}

.header .navbar-toggler-icon {
  --bs-navbar-toggler-icon-bg: url("data:image/svg+xml,%3csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 30 30'%3e%3cpath stroke='rgba%2833, 37, 41, 0.75%29' stroke-linecap='round' stroke-miterlimit='10' stroke-width='2' d='M4 7h22M4 15h22M4 23h22'/%3e%3c/svg%3e") !important;
}

.form-control::placeholder {
  opacity: 0.5;
}
</style>
