PRAGMA foreign_keys = ON;

CREATE TABLE user(
    user_id INTEGER PRIMARY KEY,
    username TEXT NOT NULL UNIQUE,
    name TEXT NOT NULL,
    type TEXT NOT NULL CHECK (type IN ('Customer','Kitchen','Cashier','Manager','Admin'))
);

CREATE TABLE customer (
    user_id INTEGER PRIMARY KEY REFERENCES user(user_id) ON DELETE CASCADE,
    loyalty_number TEXT NOT NULL UNIQUE,
    email TEXT NOT NULL UNIQUE,
    home_address TEXT NOT NULL,
    loyalty_points INTEGER NOT NULL DEFAULT 0 CHECK (loyalty_points >= 0),
    account_credit_cents INTEGER NOT NULL DEFAULT 0 CHECK (account_credit_cents >0)
);

CREATE TABLE staff (
    user_id INTEGER PRIMARY KEY REFERENCES user(user_id) ON DELETE CASCADE,
    staff_id TEXT NOT NULL UNIQUE
);

CREATE TABLE menu_item(
    item_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL UNIQUE,
    category TEXT NOT NULL CHECK (category IN ('Sandwich','Hot Beverage','Cold Beverage')),
    price_cents INTEGER NOT NULL CHECK (price_cents > 0)
);

CREATE TABLE ingredient(
    ingredient_id INTEGER PRIMARY KEY,
    code TEXT NOT NULL UNIQUE,
    display_name TEXT NOT NULL,
    unit TEXT NOT NULL,
    stock_quantity INTEGER NOT NULL DEFAULT 0 CHECK (stock_quantity >= 0)
);

CREATE TABLE menu_item_ingredient (
    item_id INTEGER NOT NULL REFERENCES menu_item ON DELETE CASCADE,
    ingredient_id INTEGER NOT NULL REFERENCES ingredient,
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    PRIMARY KEY(item_id, ingredient_id)
);

CREATE TABLE orders (
    order_number INTEGER PRIMARY KEY,
    customer_id INTEGER NOT NULL REFERENCES customer(user_id),
    source TEXT NOT NULL CHECK (source IN ('Online','In Person')),
    status TEXT NOT NULL CHECK (status IN ('In Progress','Completed','Picked Up','Cancelled')),
    payment_status TEXT NOT NULL DEFAULT 'Paid' CHECK (payment_status IN ('Paid','Refunded')),
    placed_at TEXT NOT NULL,
    cancelled_at TEXT,
    picked_up_at TEXT,
    subtotal_cents, INTEGER NOT NULL CHECK (subtotal_cents >=0),
    tax_cents INTEGER NOT NULL CHECK (tax_cents >=0),
    final_total_cents INTEGER NOT NULL CHECK (final_total_cents >=0),
    amount_charged_cents INTEGER NOT NULL CHECK (amount_charged_cents >=0),
    points_used INTEGER NOT NULL DEFAULT 0 CHECK (points_used >=0),
    points_earned INTEGER NOT NULL DEFAULT 0 CHECK (points_earned >=0),
    credit_used_cents INTEGER NOT NULL DEFAULT 0 CHECK (credit_used_cents >=0),

    CONSTRAINT orders_placed_at_format
        CHECK (placed_at GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]:[0-9][0-9]:[0-9][0-9]'),
    CONSTRAINT orders_placed_at_format
        CHECK (cancelled_at GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]:[0-9][0-9]:[0-9][0-9]'),
    CONSTRAINT orders_placed_at_format
        CHECK (picked_up_at GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]:[0-9][0-9]:[0-9][0-9]')

);

CREATE TABLE order_line (
    order_number INTEGER NOT NULL REFERENCES orders(order_number) ON DELETE CASCADE,
    line_no INTEGER NOT NULL,
    item_name TEXT NOT NULL,
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    unit_price_cents INTEGER NOT NULL CHECK (unit_price_cents >= 0),
    PRIMARY KEY (order_number, line_no)
);

CREATE TABLE payment_transaction (
    transaction_id INTEGER PRIMARY KEY,
    order_number INTEGER NOT NULL REFERENCES orders ON DELETE CASCADE,
    type TEXT NOT NULL CHECK (type IN ('Payment','Refund')),
    amount_cents INTEGER NOT NULL CHECK (amount_cents >0),
    method TEXT NOT NULL CHECK (method IN ('Dragon Credit Card','Sorcerer Credit Card','Adventurer Credit Card')),
    occured_at TEXT NOT NULL,

    CONSTRAINT transaction_occured_at_format
        CHECK (occured_at GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]:[0-9][0-9]:[0-9][0-9]')
);

CREATE VIEW order_queue AS select order_number, placed_at FROM orders WHERE status = "In Progress" ORDER BY placed_at ASC;
