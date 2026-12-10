# 📚 Stationery Store Manager

**Stationery Store Manager** is a console-based application developed in C++ to automate stationery store management.

The application provides tools for inventory management, product sales, pricing, discounts, and transaction history tracking through a simple command-line interface.

## 🎯 Project Overview

The main goal of this project is to provide an efficient, lightweight, and user-friendly solution for managing daily stationery store operations without relying on complex management systems.

## ✨ Key Features

- Adding new products to the inventory.
- Managing product stock and availability.
- Updating product prices.
- Viewing product information.
- Processing and recording sales.
- Applying and managing discounts.
- Tracking sales history.
- Undoing incorrect sales transactions.
- Validating user input and handling errors.

The application provides an interactive console menu consisting of 10 options.

## 📦 Product Structure

Each product contains the following attributes:

| Attribute | Description |
|---|---|
| Name | Unique product name using Latin characters and spaces |
| Price | Price per unit |
| Quantity | Number of units available in stock |
| Category | Product category |

### Product Categories

- `PAPER` — paper, notebooks, and notepads.
- `WRITING` — pens, pencils, and markers.
- `OTHER` — other stationery products.

## 🛠️ Technical Implementation

- **Programming language:** C++
- **User interface:** Command-Line Interface (CLI)
- **Data representation:** Structures
- **Memory management:** Dynamic memory allocation
- **Sales history:** Custom stack implemented using a linked list
- **Data structures:** Custom implementations without STL containers
- **String handling:** `std::string`
- **Error handling:** Input validation and operation verification

The application implements its own data structures and algorithms without relying on standard STL containers such as `vector`, `list`, `map`, `stack`, or `queue`.

## 🚀 Project Advantages

- Simple and intuitive user interface.
- Low system requirements.
- No external library dependencies.
- Efficient inventory management.
- Ability to undo incorrect sales transactions.
- Modular code structure.
- Easy maintenance and future expansion.

## 👥 Development Team

**Two Pizzas Team**

| Team Member | Role |
|---|---|
| Andrii | Software Developer |
| Maks | Software Developer |
| Oryslav | Software Developer |
| Sasha | Software Developer |
| Yehor | Software Developer / QA Engineer |
| Sofiia | QA Engineer / Presentation Designer |

## 🔮 Future Improvements

- Persistent inventory and sales data storage.
- Financial report generation.
- Advanced sales analytics.
- Database integration.
- Graphical User Interface (GUI).

---

**Stationery Store Manager — a simple solution for efficient store management.**

Developed by **Two Pizzas Team** © 2026.
