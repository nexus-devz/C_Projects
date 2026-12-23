/*
  Library Management System frontend
  API routes are centralized below. Adjust API_BASE or a route here if your
  final Drogon route differs. JSON keys match the current main.cpp snapshot.
*/
const API_BASE = "http://127.0.0.1:8080";

const API = {
  health: () => "/api/health",
  books: () => "/api/books",
  book: id => `/api/books/${encodeURIComponent(id)}`,
  members: () => "/api/members",
  member: id => `/api/members/${encodeURIComponent(id)}`,
  loans: () => "/api/loans",
  loansByMember: id => `/api/loans/members/${encodeURIComponent(id)}`,
  loanById: id => `/api/loans/${encodeURIComponent(id)}`, // Add GET handler in main.cpp
  borrow: bookId => `/api/books/${encodeURIComponent(bookId)}/borrow`,
  // Current local route tested by you. Change to `/api/loans/${id}` if that is your final DELETE route.
  returnLoan: id => `/api/loans/${encodeURIComponent(id)}/return`
};

const state = { books: [], members: [], loans: [], modalType: null, editingId: null };
const $ = id => document.getElementById(id);

function escapeHtml(value) {
  return String(value ?? "").replace(/[&<>"']/g, ch => ({
    "&":"&amp;", "<":"&lt;", ">":"&gt;", '"':"&quot;", "'":"&#39;"
  }[ch]));
}
function pick(obj, ...keys) {
  for (const key of keys) if (obj && obj[key] !== undefined && obj[key] !== null) return obj[key];
  return "";
}
function normalizeLoan(raw) {
  return {
    id: pick(raw, "id", "loanId", "loan_id"),
    memberId: pick(raw, "member id", "memberId", "userId", "user_id"),
    bookId: pick(raw, "book id", "bookId", "book_id"),
    borrowDate: pick(raw, "borrow date", "borrowDate", "borrow_date"),
    dueDate: pick(raw, "due date", "dueDate", "due_date"),
    returnDate: pick(raw, "return date", "returnDate", "return_date"),
    status: pick(raw, "status")
  };
}
function normalizeBook(raw) {
  return {
    id: pick(raw, "id"), title: pick(raw, "title"), author: pick(raw, "author"),
    category: pick(raw, "category"), semester: pick(raw, "semester"),
    total: Number(pick(raw, "total") || 0), borrowed: Number(pick(raw, "borrowed") || 0),
    available: Number(pick(raw, "available") || 0), status: pick(raw, "status")
  };
}
function normalizeMember(raw) {
  return {
    id: pick(raw, "id", "memId"), name: pick(raw, "name"),
    department: pick(raw, "department", "dept"), semester: pick(raw, "semester", "sem"),
    borrowed: Number(pick(raw, "borrowed", "booksKept") || 0),
    due: Number(pick(raw, "due") || 0), status: pick(raw, "status")
  };
}
async function api(path, options = {}) {
  const response = await fetch(API_BASE + path, {
    ...options,
    headers: { "Content-Type": "application/json", ...(options.headers || {}) }
  });
  const text = await response.text();
  let data = {};
  try { data = text ? JSON.parse(text) : {}; } catch { data = { message: text }; }
  if (!response.ok) {
    throw new Error(data.message || data.error || `Request failed (${response.status})`);
  }
  return data;
}
function toast(message, isError = false) {
  const node = $("toast");
  node.textContent = message;
  node.className = `toast show${isError ? " error" : ""}`;
  clearTimeout(toast.timer);
  toast.timer = setTimeout(() => node.className = "toast", 3200);
}
function statusPill(value) {
  const raw = String(value || "unknown");
  const cls = raw.toLowerCase().replace(/\s+/g, "-");
  return `<span class="status ${escapeHtml(cls)}">${escapeHtml(raw)}</span>`;
}
function isOverdue(l) {
  const due = String(l.dueDate).slice(0, 10), now = new Date();
  const today = new Date(now - now.getTimezoneOffset() * 60000).toISOString().slice(0, 10);
  return /^\d{4}-\d{2}-\d{2}$/.test(due) && due < today && !l.returnDate && String(l.status).toLowerCase() !== "returned";
}
function nameCell(list, id, key) {
  const match = list.find(x => String(x.id) === String(id));
  return match ? `${escapeHtml(match[key])}<span class="subline">ID ${escapeHtml(id)}</span>` : escapeHtml(id);
}
function showPage(name) {
  if (!$(`page-${name}`)) name = "dashboard";
  history.replaceState(null, "", `#${name}`);
  document.querySelectorAll(".page").forEach(p => p.classList.toggle("active", p.id === `page-${name}`));
  document.querySelectorAll(".nav-link[data-page]").forEach(b => b.classList.toggle("active", b.dataset.page === name));
  $("pageTitle").textContent = name[0].toUpperCase() + name.slice(1);
  $("sidebar").classList.remove("open");
}
function renderBooks() {
  const query = $("bookSearch").value.toLowerCase();
  const rows = state.books.filter(b => [b.id,b.title,b.author,b.category,b.semester].join(" ").toLowerCase().includes(query));
  $("booksBody").innerHTML = rows.length ? rows.map(b => `
    <tr>
      <td>#${escapeHtml(b.id)}</td>
      <td><span class="book-title">${escapeHtml(b.title)}</span><span class="subline">${escapeHtml(b.author)}</span></td>
      <td>${escapeHtml(b.category)}</td><td>${escapeHtml(b.semester)}</td>
      <td>${b.total}</td><td>${b.borrowed}</td><td>${b.available}</td><td>${statusPill(b.status)}</td>
      <td><div class="action-group"><button class="mini-btn" data-action="edit-book" data-id="${escapeHtml(b.id)}">Edit</button><button class="mini-btn danger" data-action="delete-book" data-id="${escapeHtml(b.id)}">Delete</button></div></td>
    </tr>`).join("") : `<tr><td colspan="9" class="empty">No matching books.</td></tr>`;
}
function renderMembers() {
  const query = $("memberSearch").value.toLowerCase();
  const rows = state.members.filter(m => [m.id,m.name,m.department,m.semester].join(" ").toLowerCase().includes(query));
  $("membersBody").innerHTML = rows.length ? rows.map(m => `
    <tr><td>#${escapeHtml(m.id)}</td><td><span class="book-title">${escapeHtml(m.name)}</span></td>
    <td>${escapeHtml(m.department)}</td><td>${escapeHtml(m.semester)}</td><td>${m.borrowed}</td><td>${m.due}</td><td>${statusPill(m.status)}</td>
    <td><div class="action-group"><button class="mini-btn" data-action="edit-member" data-id="${escapeHtml(m.id)}">Edit</button><button class="mini-btn danger" data-action="delete-member" data-id="${escapeHtml(m.id)}">Delete</button></div></td></tr>`).join("") : `<tr><td colspan="8" class="empty">No matching members.</td></tr>`;
}
function renderLoans(target = "loansBody", loans = state.loans) {
  const filter = target === "loansBody" ? $("loanFilter").value : "";
  if (target === "loansBody") state.view = loans;
  const rows = loans.map(normalizeLoan).filter(l => {
    const returned = Boolean(l.returnDate) || String(l.status).toLowerCase() === "returned";
    return !filter || (filter === "overdue" ? isOverdue(l) : filter === "returned" ? returned : !returned);
  });
  $(target).innerHTML = rows.length ? rows.map(l => `
    <tr><td>${l.id !== "" ? "#" + escapeHtml(l.id) : '<span class="muted">Not returned by API</span>'}</td>
    <td>${nameCell(state.members, l.memberId, "name")}</td><td>${nameCell(state.books, l.bookId, "title")}</td>
    <td>${escapeHtml(l.borrowDate || "—")}</td><td>${escapeHtml(l.dueDate || "—")}</td>
    <td>${escapeHtml(l.returnDate || "—")}</td><td>${statusPill(isOverdue(l) ? "Overdue" : l.status)}</td>
    <td>${l.id !== "" && String(l.status).toLowerCase() !== "returned" && !l.returnDate
      ? `<button class="mini-btn" data-action="return-loan" data-id="${escapeHtml(l.id)}">Return</button>`
      : (l.id === "" ? '<span class="muted">Loan ID missing</span>' : "—")}</td></tr>`).join("") : `<tr><td colspan="8" class="empty">No loan records found.</td></tr>`;
}
function renderDashboard() {
  $("statBooks").textContent = state.books.length;
  $("statAvailable").textContent = state.books.reduce((sum,b) => sum + b.available, 0);
  $("statMembers").textContent = state.members.length;
  $("statLoans").textContent = state.loans.map(normalizeLoan).filter(l => String(l.status).toLowerCase() === "borrowed").length;
  const late = state.loans.map(normalizeLoan).filter(isOverdue).length;
  $("statOverdue").textContent = late ? `${late} overdue` : "Currently borrowed";
  const recent = [...state.loans].slice(-5).reverse();
  $("recentLoansBody").innerHTML = recent.length ? recent.map(raw => {
    const l = normalizeLoan(raw);
    return `<tr><td>${l.id !== "" ? "#" + escapeHtml(l.id) : "—"}</td><td>${nameCell(state.members, l.memberId, "name")}</td><td>${nameCell(state.books, l.bookId, "title")}</td><td>${escapeHtml(l.dueDate || "—")}</td><td>${statusPill(isOverdue(l) ? "Overdue" : l.status)}</td></tr>`;
  }).join("") : `<tr><td colspan="5" class="empty">No loan records found.</td></tr>`;
}
async function loadBooks() {
  const data = await api(API.books());
  state.books = (data.books || (Array.isArray(data) ? data : [])).map(normalizeBook);
  renderBooks(); renderLoans("loansBody", state.view || state.loans); renderDashboard();
}
async function loadMembers() {
  const data = await api(API.members());
  state.members = (data.members || (Array.isArray(data) ? data : [])).map(normalizeMember);
  renderMembers(); renderLoans("loansBody", state.view || state.loans); renderDashboard();
}
async function loadLoans() {
  const data = await api(API.loans());
  state.loans = (data.loans || (Array.isArray(data) ? data : []));
  renderLoans(); renderDashboard();
}
async function refreshAll() {
  try {
    await Promise.all([loadBooks(), loadMembers(), loadLoans()]);
    toast("Library data refreshed.");
  } catch (err) { toast(err.message, true); }
}
async function checkApi() {
  try {
    const data = await api(API.health());
    $("apiDot").className = "dot online";
    $("apiStatus").textContent = data.message || "API connected";
  } catch (err) {
    $("apiDot").className = "dot offline";
    $("apiStatus").textContent = "API unavailable";
  }
}
function openModal(type, record = null) {
  state.modalType = type;
  state.editingId = record ? record.id : null;
  const isEdit = Boolean(record);
  const fields = type === "book" ? [
    ["title","Title","text",record?.title],["author","Author","text",record?.author],
    ["category","Category","text",record?.category],["semester","Semester","text",record?.semester],
    ["total","Total copies","number",record?.total]
  ] : [
    ["id","Member ID","number",record?.id],["name","Full name","text",record?.name],
    ["department","Department","text",record?.department],["semester","Semester","text",record?.semester]
  ];
  $("modalTitle").textContent = `${isEdit ? "Edit" : "Add"} ${type}`;
  $("saveRecordBtn").textContent = isEdit ? "Save changes" : `Add ${type}`;
  $("modalFields").innerHTML = fields.map(([name,label,inputType,value]) => `
    <label class="field ${name === "title" || name === "name" ? "full" : ""}">
      <span>${label}</span><input name="${name}" type="${inputType}" ${inputType === "number" ? 'min="1"' : ""} required value="${escapeHtml(value ?? "")}" placeholder="${label}">
    </label>`).join("");
  showModal();
}
function closeModal() { $("modalBackdrop").hidden = true; $("recordForm").reset(); state.opener?.focus(); }
function showModal() { state.opener = document.activeElement; $("modalBackdrop").hidden = false; $("modalFields").querySelector("input")?.focus(); }
async function saveRecord(event) {
  event.preventDefault();
  const form = new FormData(event.currentTarget);
  const body = Object.fromEntries(form.entries());
  if (state.modalType === "book") {
    body.total = Number(body.total);
    const path = state.editingId ? API.book(state.editingId) : API.books();
    await api(path, { method: state.editingId ? "PUT" : "POST", body: JSON.stringify(body) });
    await loadBooks();
  } else {
    body.id = Number(body.id);
    const isEdit = Boolean(state.editingId);
    // Current main.cpp expects "id" for POST and "memId" for PUT.
    const payload = isEdit ? { memId: body.id, name: body.name, department: body.department, semester: body.semester } : body;
    const path = isEdit ? API.member(state.editingId) : API.members();
    await api(path, { method: isEdit ? "PUT" : "POST", body: JSON.stringify(payload) });
    await loadMembers();
  }
  closeModal();
  toast(`${state.modalType === "book" ? "Book" : "Member"} ${state.editingId ? "updated" : "added"} successfully.`);
}
async function deleteRecord(type, id) {
  if (!confirm(`Delete ${type} #${id}? This cannot be undone.`)) return;
  await api(type === "book" ? API.book(id) : API.member(id), { method: "DELETE" });
  if (type === "book") await loadBooks(); else await loadMembers();
  toast(`${type[0].toUpperCase()+type.slice(1)} deleted.`);
}
async function borrowBook() {
  const bookId = $("borrowBookId").value;
  const userId = $("borrowMemberId").value;
  if (!bookId || !userId) throw new Error("Enter both a book ID and a member ID.");
  await api(API.borrow(bookId), { method: "POST", body: JSON.stringify({ userId: Number(userId) }) });
  closeModal(); await Promise.all([loadBooks(), loadMembers(), loadLoans()]);
  toast("Book borrowed successfully.");
}
function openBorrowModal() {
  state.modalType = "borrow"; state.editingId = null;
  $("modalTitle").textContent = "Borrow a book";
  $("saveRecordBtn").textContent = "Borrow book";
  $("modalFields").innerHTML = `
    <label class="field"><span>Book ID</span><input id="borrowBookId" type="number" min="1" required placeholder="Book ID"></label>
    <label class="field"><span>Member ID</span><input id="borrowMemberId" type="number" min="1" required placeholder="Member ID"></label>
    <p class="muted full">Borrow date and due date are generated by the database.</p>`;
  showModal();
}
async function findLoanById(id) {
  const result = $("loanLookupResult");
  result.textContent = "Searching…";
  try {
    const data = await api(API.loanById(id)); // Implement GET /api/loans/{id} in main.cpp
    const loan = normalizeLoan(data.loan || data);
    result.innerHTML = `<div class="lookup-grid">
      <div><small>Loan ID</small><b>#${escapeHtml(loan.id || id)}</b></div>
      <div><small>Member ID</small><b>${escapeHtml(loan.memberId)}</b></div>
      <div><small>Book ID</small><b>${escapeHtml(loan.bookId)}</b></div>
      <div><small>Borrow date</small><b>${escapeHtml(loan.borrowDate || "—")}</b></div>
      <div><small>Due date</small><b>${escapeHtml(loan.dueDate || "—")}</b></div>
      <div><small>Return date</small><b>${escapeHtml(loan.returnDate || "—")}</b></div>
      <div><small>Status</small>${statusPill(loan.status)}</div>
    </div>`;
  } catch (err) { result.textContent = err.message; }
}
async function findMemberLoans(id) {
  const data = await api(API.loansByMember(id));
  const loans = data.loans || [];
  $("memberLoansHint").innerHTML = `<b>${loans.length}</b> loan record(s) found for member #${escapeHtml(id)}. <button type="button" class="text-btn" id="showAllLoans">Show all loans</button>`;
  renderLoans("loansBody", loans);
}
async function returnLoan(id) {
  if (!confirm(`Return loan #${id}? The database will set the return date automatically.`)) return;
  await api(API.returnLoan(id), { method: "DELETE" });
  await Promise.all([loadBooks(), loadMembers(), loadLoans()]);
  toast(`Loan #${id} returned.`);
}

document.querySelectorAll(".nav-link[data-page]").forEach(btn => btn.addEventListener("click", () => showPage(btn.dataset.page)));
document.querySelectorAll("[data-go]").forEach(btn => btn.addEventListener("click", () => showPage(btn.dataset.go)));
$("mobileMenu").addEventListener("click", () => $("sidebar").classList.toggle("open"));
$("refreshBtn").addEventListener("click", refreshAll);
$("checkApiBtn").addEventListener("click", checkApi);
$("loadBooksBtn").addEventListener("click", () => loadBooks().catch(e => toast(e.message,true)));
$("loadMembersBtn").addEventListener("click", () => loadMembers().catch(e => toast(e.message,true)));
$("loadLoansBtn").addEventListener("click", () => loadLoans().catch(e => toast(e.message,true)));
$("addBookBtn").addEventListener("click", () => openModal("book"));
$("addMemberBtn").addEventListener("click", () => openModal("member"));
$("openBorrowBtn").addEventListener("click", openBorrowModal);
$("closeModal").addEventListener("click", closeModal);
$("cancelModal").addEventListener("click", closeModal);
$("modalBackdrop").addEventListener("click", e => { if (e.target === $("modalBackdrop")) closeModal(); });
$("recordForm").addEventListener("submit", async e => {
  e.preventDefault();
  const save = $("saveRecordBtn");
  if (save.disabled) return;
  save.disabled = true;
  try {
    if (state.modalType === "borrow") { e.preventDefault(); await borrowBook(); }
    else await saveRecord(e);
  } catch (err) { toast(err.message, true); }
  finally { save.disabled = false; }
});
$("bookSearch").addEventListener("input", renderBooks);
$("memberSearch").addEventListener("input", renderMembers);
$("loanLookupForm").addEventListener("submit", e => {
  e.preventDefault(); findLoanById($("loanLookupId").value);
});
$("memberLoansForm").addEventListener("submit", async e => {
  e.preventDefault();
  try { await findMemberLoans($("memberLoansId").value); }
  catch (err) { toast(err.message, true); }
});
document.addEventListener("click", async e => {
  const btn = e.target.closest("[data-action]");
  if (!btn) return;
  const id = btn.dataset.id;
  try {
    if (btn.dataset.action === "edit-book") openModal("book", state.books.find(x => String(x.id) === String(id)));
    if (btn.dataset.action === "edit-member") openModal("member", state.members.find(x => String(x.id) === String(id)));
    if (btn.dataset.action === "delete-book") await deleteRecord("book", id);
    if (btn.dataset.action === "delete-member") await deleteRecord("member", id);
    if (btn.dataset.action === "return-loan") await returnLoan(id);
  } catch (err) { toast(err.message, true); }
});
// Sortable columns: the order is kept when a table re-renders
document.querySelectorAll("table").forEach(table => {
  const body = table.tBodies[0], heads = [...table.tHead.rows[0].cells];
  let col = -1, dir = 1;
  const observer = new MutationObserver(() => sort());
  function sort() {
    if (col < 0 || body.querySelector(".empty")) return;
    [...body.rows].sort((a, b) => dir * a.cells[col].textContent.localeCompare(b.cells[col].textContent, undefined, { numeric: true }))
      .forEach(row => body.appendChild(row));
    observer.takeRecords();
  }
  observer.observe(body, { childList: true });
  heads.forEach((th, i) => {
    if (th.textContent.startsWith("Action")) return;
    th.tabIndex = 0;
    const choose = () => {
      dir = col === i ? -dir : 1; col = i;
      heads.forEach(h => h.removeAttribute("aria-sort"));
      th.setAttribute("aria-sort", dir > 0 ? "ascending" : "descending");
      sort();
    };
    th.addEventListener("click", choose);
    th.addEventListener("keydown", e => { if (e.key === "Enter" || e.key === " ") { e.preventDefault(); choose(); } });
  });
});
// CSV export of the rows currently shown
document.querySelectorAll(".table-tools").forEach(tools => {
  const panel = tools.parentElement, button = document.createElement("button");
  button.className = "btn"; button.textContent = "Export CSV";
  button.addEventListener("click", () => {
    if (panel.querySelector("tbody .empty")) return toast("There is nothing to export.", true);
    const heads = [...panel.querySelectorAll("th")].map(th => th.textContent);
    const rows = [...panel.querySelectorAll("tr")].map(tr => [...tr.cells]
      .filter((_, i) => !heads[i].startsWith("Action"))
      .map(cell => {
        const text = [...cell.childNodes].map(n => n.textContent.trim()).join(" ").trim();
        return `"${(/^[=+\-@]/.test(text) ? "'" + text : text).replace(/"/g, '""')}"`;
      }).join(","));
    const link = document.createElement("a");
    link.href = URL.createObjectURL(new Blob(["\ufeff" + rows.join("\n")], { type: "text/csv" }));
    link.download = `${panel.closest(".page").id.replace("page-", "")}.csv`;
    link.click(); URL.revokeObjectURL(link.href);
  });
  tools.appendChild(button);
});
$("loanFilter").addEventListener("change", () => renderLoans("loansBody", state.view || state.loans));
document.addEventListener("click", e => {
  if (e.target.id === "showAllLoans") { $("memberLoansHint").textContent = "Enter a member ID to list their loans below."; renderLoans(); }
  if (!e.target.closest("#sidebar, #mobileMenu")) $("sidebar").classList.remove("open");
});
document.addEventListener("keydown", e => {
  if (e.key === "Escape") { if (!$("modalBackdrop").hidden) closeModal(); $("sidebar").classList.remove("open"); }
  if (e.key === "/" && $("modalBackdrop").hidden && !e.target.closest("input, select")) {
    const search = document.querySelector(".page.active .search");
    if (search) { e.preventDefault(); search.focus(); }
  }
});
showPage(location.hash.slice(1));
$("todayLabel").textContent = new Intl.DateTimeFormat(undefined, { weekday:"short", month:"short", day:"numeric" }).format(new Date());
checkApi();
refreshAll().catch(err => toast(err.message, true));
