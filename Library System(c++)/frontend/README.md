# Library Management System — Frontend

A plain HTML/CSS/JavaScript frontend for the C++17 + Drogon + SQLite library project.

## Files
- `index.html` — page structure
- `styles.css` — responsive UI styling
- `app.js` — API configuration, fetch calls, rendering, forms and actions

## Run it
From this folder in PowerShell:

```powershell
python -m http.server 5500
```

Open `http://127.0.0.1:5500`.

Start your Drogon backend separately on `127.0.0.1:8080`.

## API configuration
At the top of `app.js`:
- `API_BASE` is the backend base URL.
- `API` contains all route paths in one place.

The routes are based on the `main(1).cpp` snapshot reviewed for this project. The return route is set to `DELETE /api/loans/{id}/return`, matching the local route you previously tested. If your final route is `DELETE /api/loans/{id}`, change `returnLoan` in the `API` object.

## Loan-by-ID route to add in main.cpp
The frontend calls:

```http
GET /api/loans/{id}
```

Expected JSON shape (either wrapped as `{ "loan": {...} }` or returned as the object directly):

```json
{
  "id": 12,
  "userId": 1001,
  "bookId": 7,
  "borrowDate": "2026-12-24",
  "dueDate": "2027-01-08",
  "returnDate": null,
  "status": "borrowed"
}
```

The frontend also understands the current spaced JSON keys (`"member id"`, `"book id"`, `"borrow date"`, `"due date"`, `"return date"`).

## Important response fields for the Loans table
Your current `GET /api/loans` and `GET /api/loans/members/{id}` handlers in the saved `main(1).cpp` snapshot do not include `loan.id` or `return_date` in each loan object. Add these when preparing the JSON so the frontend can show the loan ID and enable the correct return action:

```cpp
item["id"] = loan.id;
item["return date"] = loan.returnDate;
```

Keep the other fields your handler already returns.

## Notes
- Book create/update payloads match the current handlers: `title`, `author`, `category`, `semester`, `total`.
- Member create uses `id`, `name`, `department`, `semester`; update uses `memId`, `name`, `department`, `semester`, matching the current saved handler.
- Borrow uses `POST /api/books/{bookId}/borrow` with `{ "userId": 123 }`.
- The frontend does not send borrow or return dates; your database generates those automatically.
- This frontend is prepared for the GET-by-loan-ID handler, but that route must be implemented in `main.cpp` before the lookup will work.


## Return button behavior
The Loans table displays a Return button for every loan that has a loan ID and is not already returned (including records with a null return date). The list API must include `id` and `return date` in each loan object for this action to appear reliably.

## Interface design update
The interface has been redesigned with a light neutral workspace, a single indigo accent, Inter typography, consistent SVG line icons, accessible focus states, responsive layouts, and reduced-motion support. The existing `app.js` API configuration, routes, forms, search, CRUD actions, loan lookup, borrow, and return behavior are preserved.
