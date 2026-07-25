/* =====================================================
   CARA STORE — MAIN SCRIPT
   Handles: mobile nav, cart (localStorage), product cards,
   single product gallery/tabs, cart page render,
   contact form, newsletter, back-to-top
   ===================================================== */

const CART_KEY = "cara_cart";

/* ---------- CART HELPERS ---------- */
function getCart() {
  try {
    return JSON.parse(localStorage.getItem(CART_KEY)) || [];
  } catch (e) {
    return [];
  }
}

function saveCart(cart) {
  localStorage.setItem(CART_KEY, JSON.stringify(cart));
  updateCartCount();
}

function addToCart(item) {
  const cart = getCart();
  const existing = cart.find(
    (p) => p.id === item.id && p.size === item.size && p.color === item.color
  );
  if (existing) {
    existing.qty += item.qty || 1;
  } else {
    cart.push({ ...item, qty: item.qty || 1 });
  }
  saveCart(cart);
}

function removeFromCart(index) {
  const cart = getCart();
  cart.splice(index, 1);
  saveCart(cart);
  renderCartPage();
}

function updateCartQty(index, qty) {
  const cart = getCart();
  if (!cart[index]) return;
  cart[index].qty = Math.max(1, qty);
  saveCart(cart);
  renderCartPage();
}

function cartCount() {
  return getCart().reduce((sum, item) => sum + item.qty, 0);
}

function updateCartCount() {
  document.querySelectorAll(".cart-count").forEach((el) => {
    el.textContent = cartCount();
  });
}

/* ---------- MOBILE NAV ---------- */
function initMobileNav() {
  const toggle = document.getElementById("mobile-menu-toggle");
  const overlay = document.getElementById("mobile-nav-overlay");
  const close = document.getElementById("mobile-nav-close");
  if (!toggle || !overlay) return;

  toggle.addEventListener("click", () => overlay.classList.add("open"));
  if (close) close.addEventListener("click", () => overlay.classList.remove("open"));
  overlay.querySelectorAll("a").forEach((a) =>
    a.addEventListener("click", () => overlay.classList.remove("open"))
  );
}

/* ---------- BACK TO TOP ---------- */
function initBackToTop() {
  const btn = document.getElementById("back-to-top");
  if (!btn) return;
  window.addEventListener("scroll", () => {
    btn.classList.toggle("show", window.scrollY > 400);
  });
  btn.addEventListener("click", () => window.scrollTo({ top: 0, behavior: "smooth" }));
}

/* ---------- PRODUCT CARD "ADD TO CART" (shop/home grids) ---------- */
function initProductCards() {
  document.querySelectorAll(".pro .cart-icon-btn").forEach((btn) => {
    btn.addEventListener("click", (e) => {
      e.preventDefault();
      const card = btn.closest(".pro");
      const item = {
        id: card.dataset.id,
        name: card.dataset.name,
        price: parseFloat(card.dataset.price),
        img: card.dataset.img,
        size: "M",
        color: "default",
        qty: 1,
      };
      addToCart(item);
      flashButton(btn);
    });
  });
}

function flashButton(btn) {
  const original = btn.innerHTML;
  btn.innerHTML = '<i class="fas fa-check"></i>';
  btn.style.background = "#1eb15a";
  setTimeout(() => {
    btn.innerHTML = original;
    btn.style.background = "";
  }, 900);
}

/* ---------- SINGLE PRODUCT PAGE ---------- */
function initSingleProduct() {
  const mainImg = document.getElementById("main-product-img");
  if (!mainImg) return;

  // thumbnail gallery
  document.querySelectorAll(".small-img-col").forEach((thumb) => {
    thumb.addEventListener("click", () => {
      document.querySelectorAll(".small-img-col").forEach((t) => t.classList.remove("active-img"));
      thumb.classList.add("active-img");
      mainImg.src = thumb.querySelector("img").src;
    });
  });

  // size selector
  document.querySelectorAll(".size-options span").forEach((el) => {
    el.addEventListener("click", () => {
      document.querySelectorAll(".size-options span").forEach((s) => s.classList.remove("active"));
      el.classList.add("active");
    });
  });

  // color selector
  document.querySelectorAll(".color-options span").forEach((el) => {
    el.addEventListener("click", () => {
      document.querySelectorAll(".color-options span").forEach((s) => s.classList.remove("active"));
      el.classList.add("active");
    });
  });

  // quantity box
  const qtyInput = document.getElementById("sp-qty");
  document.getElementById("qty-plus")?.addEventListener("click", () => {
    qtyInput.value = parseInt(qtyInput.value || 1) + 1;
  });
  document.getElementById("qty-minus")?.addEventListener("click", () => {
    qtyInput.value = Math.max(1, parseInt(qtyInput.value || 1) - 1);
  });

  // tabs
  document.querySelectorAll(".tab-nav button").forEach((btn) => {
    btn.addEventListener("click", () => {
      document.querySelectorAll(".tab-nav button").forEach((b) => b.classList.remove("active"));
      document.querySelectorAll(".tab-content").forEach((c) => c.classList.remove("active"));
      btn.classList.add("active");
      document.getElementById(btn.dataset.tab).classList.add("active");
    });
  });

  // add to cart
  document.getElementById("sp-add-cart")?.addEventListener("click", () => {
    const wrap = document.getElementById("sproduct1");
    const activeSize = document.querySelector(".size-options span.active");
    const activeColor = document.querySelector(".color-options span.active");
    const item = {
      id: wrap.dataset.id,
      name: wrap.dataset.name,
      price: parseFloat(wrap.dataset.price),
      img: mainImg.src,
      size: activeSize ? activeSize.textContent.trim() : "M",
      color: activeColor ? activeColor.dataset.color : "default",
      qty: parseInt(qtyInput.value || 1),
    };
    addToCart(item);
    const msg = document.getElementById("sp-add-msg");
    if (msg) {
      msg.classList.add("show");
      setTimeout(() => msg.classList.remove("show"), 2000);
    }
  });
}

/* ---------- CART PAGE ---------- */
function renderCartPage() {
  const tbody = document.getElementById("cart-body");
  if (!tbody) return;

  const cart = getCart();
  const emptyState = document.getElementById("empty-cart-state");
  const tableWrap = document.getElementById("cart-table-wrap");
  const addWrap = document.getElementById("cart-add");

  if (cart.length === 0) {
    if (tableWrap) tableWrap.style.display = "none";
    if (addWrap) addWrap.style.display = "none";
    if (emptyState) emptyState.style.display = "block";
    return;
  }

  if (tableWrap) tableWrap.style.display = "block";
  if (addWrap) addWrap.style.display = "flex";
  if (emptyState) emptyState.style.display = "none";

  tbody.innerHTML = "";
  let subtotal = 0;

  cart.forEach((item, index) => {
    const lineTotal = item.price * item.qty;
    subtotal += lineTotal;

    const tr = document.createElement("tr");
    tr.innerHTML = `
      <td>
        <div class="cart-product">
          <img src="${item.img}" alt="${item.name}">
          <div>
            <div class="cp-name">${item.name}</div>
            <div class="cp-meta">Size: ${item.size} ${item.color !== "default" ? "· Color: " + item.color : ""}</div>
          </div>
        </div>
      </td>
      <td>$${item.price.toFixed(2)}</td>
      <td>
        <div class="qty-box">
          <button class="cart-qty-minus" data-index="${index}">-</button>
          <input type="text" readonly value="${item.qty}">
          <button class="cart-qty-plus" data-index="${index}">+</button>
        </div>
      </td>
      <td>$${lineTotal.toFixed(2)}</td>
      <td><i class="fas fa-trash-alt remove-row" data-index="${index}"></i></td>
    `;
    tbody.appendChild(tr);
  });

  const shipping = subtotal > 0 ? 15 : 0;
  const total = subtotal + shipping;

  document.getElementById("cart-subtotal").textContent = "$" + subtotal.toFixed(2);
  document.getElementById("cart-shipping").textContent = "$" + shipping.toFixed(2);
  document.getElementById("cart-total").textContent = "$" + total.toFixed(2);

  tbody.querySelectorAll(".remove-row").forEach((el) => {
    el.addEventListener("click", () => removeFromCart(parseInt(el.dataset.index)));
  });
  tbody.querySelectorAll(".cart-qty-plus").forEach((el) => {
    el.addEventListener("click", () => {
      const cart2 = getCart();
      updateCartQty(parseInt(el.dataset.index), cart2[el.dataset.index].qty + 1);
    });
  });
  tbody.querySelectorAll(".cart-qty-minus").forEach((el) => {
    el.addEventListener("click", () => {
      const cart2 = getCart();
      updateCartQty(parseInt(el.dataset.index), cart2[el.dataset.index].qty - 1);
    });
  });
}

/* ---------- CONTACT FORM ---------- */
function initContactForm() {
  const form = document.getElementById("contact-form");
  if (!form) return;
  form.addEventListener("submit", (e) => {
    e.preventDefault();
    const msg = document.getElementById("contact-form-msg");
    msg.textContent = "Thanks! Your message has been sent — we'll reply within 24 hours.";
    msg.classList.add("show", "success");
    form.reset();
    setTimeout(() => msg.classList.remove("show"), 4000);
  });
}

/* ---------- NEWSLETTER FORM ---------- */
function initNewsletterForm() {
  document.querySelectorAll("#newsletter form").forEach((form) => {
    form.addEventListener("submit", (e) => {
      e.preventDefault();
      const btn = form.querySelector("button");
      const original = btn.textContent;
      btn.textContent = "Subscribed!";
      form.reset();
      setTimeout(() => (btn.textContent = original), 2200);
    });
  });
}

/* ---------- IMAGE FALLBACKS ---------- */
function initImageFallbacks() {
  const fallbackSvg = `<svg xmlns="http://www.w3.org/2000/svg" width="400" height="300"><rect width="100%" height="100%" fill="#e7e7f1"/><text x="50%" y="50%" dominant-baseline="middle" text-anchor="middle" fill="#6e7191" font-family="Arial, sans-serif" font-size="18">Image unavailable</text></svg>`;
  const fallbackSrc = `data:image/svg+xml;charset=UTF-8,${encodeURIComponent(fallbackSvg)}`;

  document.querySelectorAll("img").forEach((img) => {
    img.addEventListener("error", () => {
      if (!img.dataset.fallback) {
        img.dataset.fallback = "true";
        img.src = fallbackSrc;
      }
    });

    if (!img.complete || img.naturalWidth === 0) {
      img.dispatchEvent(new Event("error"));
    }
  });
}

/* ---------- SHOP SIDEBAR (mobile toggle only, filters are decorative) ---------- */
function initShopSort() {
  const sortSelect = document.getElementById("shop-sort");
  const grid = document.getElementById("shop-grid");
  if (!sortSelect || !grid) return;

  sortSelect.addEventListener("change", () => {
    const cards = Array.from(grid.children);
    const val = sortSelect.value;
    cards.sort((a, b) => {
      const pa = parseFloat(a.dataset.price);
      const pb = parseFloat(b.dataset.price);
      if (val === "low") return pa - pb;
      if (val === "high") return pb - pa;
      return 0;
    });
    cards.forEach((c) => grid.appendChild(c));
  });
}

/* ---------- INIT ---------- */
document.addEventListener("DOMContentLoaded", () => {
  updateCartCount();
  initMobileNav();
  initBackToTop();
  initProductCards();
  initSingleProduct();
  renderCartPage();
  initContactForm();
  initNewsletterForm();
  initShopSort();
  initImageFallbacks();
});