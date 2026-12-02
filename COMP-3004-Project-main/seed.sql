PRAGMA foreign_keys = ON;

INSERT INTO user VALUES
    (1, 'aarcher',        'Alice Archer',       'Customer'),
    (2, 'bbrightblade',   'Bruno Brightblade',  'Customer'),
    (3, 'cwells',         'Cora Wells',         'Customer'),
    (4, 'dstone',         'Dmitri Stone',       'Customer'),
    (5, 'efrost',         'Elena Frost',        'Customer'),
    (6, 'ttortoise',      'Timmy Tortoise',     'Kitchen'),
    (7, 'kkettle',        'Kira Kettle',        'Kitchen'),
    (8, 'hhare',          'Harold Hare',        'Cashier'),
    (9, 'rrapid',         'Rosa Rapid',         'Cashier'),
    (10,'mmoss',          'Magnus Moss',        'Manager'),
    (11,'ssysop',         'Sage Sysop',        'Admin');

INSERT INTO customer VALUES
    (1, 'LP-100001', 'alice.archer@hintonville.ca', '12 Elm Lane, Hintonville', 10, 500),
    (2, 'LP-100002', 'bruno.b@hintonville.ca', '48 Orchard Road, Hintonville', 15, 800),
    (3, 'LP-100003', 'cora.wells@hintonville.ca', '7 Mill Street, Hintonville', 12, 600),
    (4, 'LP-100004', 'd.stone@hintonville.ca', '301 Quarry Way, Hintonville', 8, 1000),
    (5, 'LP-100005', 'elena.frost@hintonville.ca', '90 Glacier Court, Hintonville', 5, 1200);

INSERT INTO staff VALUES
    (6, 'K-001'),(7, 'K-002'),(8, 'C-001'),(9, 'C-002'),(10, 'M-001'),(11, 'A-001');

INSERT INTO ingredient VALUES
    (1, 'Bread', 'Bread', 'slices', 0),
    (2, 'Turkey','Turkey','g', 0),
    (3, 'Bacon','Bacon','strips',0),
    (4, 'Lettuce','Lettuce','g',0),
    (5, 'Tomato','Tomato','slices',0),
    (6, 'CheddarCheese','Cheddar Cheese','g',0),
    (7, 'Ham','Ham','g',0),
    (8, 'Butter','Butter','g',0),
    (9, 'Tortilla','Tortilla','piece',0),
    (10,'Hummus','Hummus','g',0),
    (11,'Cucumber','Cucumber','g',0),
    (12,'CoffeeBeans','Coffee Beans','g',0),
    (13,'Water','Water','ml',0),
    (14,'Milk','Milk','ml',0),
    (15,'ChocolateSyrup','Chocolate Syrup','ml',0),
    (16,'ChaiConcentrate','Chai Concentrate','ml',0),
    (17,'TeaBags','Tea Bags','bags',0),
    (18,'Ice','Ice','g',0),
    (19,'ColdBrewConcentrate','Cold Brew Concentrate','ml',0),
    (20,'LemonJuice','Lemon Juice','ml',0),
    (21,'Sugar','Sugar','g',0);


INSERT INTO menu_item VALUES
    (1, 'Dragon Club','Sandwich',950),
    (2, 'Hobbit Melt','Sandwich',875),
    (3, 'Sorcerer''s Veggie Wrap','Sandwich',825),
    (4, 'Dragon Fire Espresso','Hot Beverage',325),
    (5, 'Mount Doom Mocha','Hot Beverage',475),
    (6, 'Harold''s Hot Chocolate','Hot Beverage',425),
    (7, 'Timmy''s Chai Latte','Hot Beverage',450),
    (8, 'Iced Dorc Tea','Cold Beverage',375),
    (9, 'Frosty Dragon Cold Brew','Cold Beverage',450),
    (10,'Lemon Elixir','Cold Beverage',395);

INSERT INTO menu_item_ingredient VALUES
    (1, 1, 3), (1, 2, 80), (1, 3, 2), (1, 4, 20), (1,5,2),
    (2, 1, 2), (2, 6, 60), (2, 7, 50), (2, 8, 10),
    (3,9,1),(3,10,40),(3,4,20),(3,11,30),(3,5,2),
    (4,12,18),(4,13,60),
    (5,12,18),(5,14,200),(5,15,30),
    (6,14,250),(6,15,40),
    (7,16,80),(7,14,200),
    (8,17,2),(8,18,150),(8,13,250),
    (9,19,120),(9,18,150),(9,13,100),
    (10,20,60),(10,21,15),(10,18,150),(10,13,250);


INSERT INTO orders(order_number, customer_id, source, status, placed_at, cancelled_at, picked_up_at, subtotal_cents, tax_cents, final_total_cents, amount_charged_cents, points_used, points_earned, credit_used_cents) VALUES
  (1001, 1, 'In Person','Picked Up','2026-09-01:09:00', NULL,          '2026-09-01:11:00', 0,0,0,0, 0,0,   0),
  (1002, 1, 'Online',   'Picked Up','2026-09-05:09:30', NULL,          '2026-09-05:11:30', 0,0,0,0, 5,0,   0),
  (1003, 1, 'Online',   'Picked Up','2026-09-09:10:00', NULL,          '2026-09-09:12:00', 0,0,0,0, 0,0, 300),
  (1004, 1, 'Online',   'Cancelled','2026-09-13:10:30', '2026-09-13:11:00', NULL,          0,0,0,0, 4,0, 200),
  (1005, 1, 'Online',   'Picked Up','2026-09-17:11:00', NULL,          '2026-09-17:13:00', 0,0,0,0, 0,0,   0),
  (1006, 2, 'In Person','Picked Up','2026-09-02:09:00', NULL,          '2026-09-02:11:00', 0,0,0,0, 0,0,   0),
  (1007, 2, 'Online',   'Picked Up','2026-09-06:09:30', NULL,          '2026-09-06:11:30', 0,0,0,0, 8,0,   0),
  (1008, 2, 'Online',   'Picked Up','2026-09-10:10:00', NULL,          '2026-09-10:12:00', 0,0,0,0, 0,0, 400),
  (1009, 2, 'Online',   'Cancelled','2026-09-14:10:30', '2026-09-14:11:00', NULL,          0,0,0,0, 0,0,   0),
  (1010, 2, 'In Person','Picked Up','2026-09-18:11:00', NULL,          '2026-09-18:13:00', 0,0,0,0, 0,0,   0),
  (1011, 3, 'Online',   'Picked Up','2026-09-03:09:00', NULL,          '2026-09-03:11:00', 0,0,0,0, 0,0,   0),
  (1012, 3, 'Online',   'Cancelled','2026-09-07:09:30', '2026-09-07:10:00', NULL,          0,0,0,0, 5,0,   0),
  (1013, 3, 'Online',   'Picked Up','2026-09-11:10:00', NULL,          '2026-09-11:12:00', 0,0,0,0, 0,0, 250),
  (1014, 3, 'Online',   'Picked Up','2026-09-15:10:30', NULL,          '2026-09-15:12:30', 0,0,0,0, 3,0,   0),
  (1015, 3, 'In Person','Picked Up','2026-09-19:11:00', NULL,          '2026-09-19:13:00', 0,0,0,0, 0,0,   0),
  (1016, 4, 'In Person','Picked Up','2026-09-04:09:00', NULL,          '2026-09-04:11:00', 0,0,0,0, 0,0,   0),
  (1017, 4, 'Online',   'Picked Up','2026-09-08:09:30', NULL,          '2026-09-08:11:30', 0,0,0,0, 0,0, 300),
  (1018, 4, 'Online',   'Cancelled','2026-09-12:10:00', '2026-09-12:10:30', NULL,          0,0,0,0, 6,0, 400),
  (1019, 4, 'Online',   'Picked Up','2026-09-16:10:30', NULL,          '2026-09-16:12:30', 0,0,0,0, 0,0,   0),
  (1020, 4, 'Online',   'Picked Up','2026-09-20:11:00', NULL,          '2026-09-20:13:00', 0,0,0,0, 2,0,   0),
  (1021, 5, 'Online',   'Picked Up','2026-09-05:09:00', NULL,          '2026-09-05:11:00', 0,0,0,0, 0,0,   0),
  (1022, 5, 'Online',   'Picked Up','2026-09-09:09:30', NULL,          '2026-09-09:11:30', 0,0,0,0, 0,0, 500),
  (1023, 5, 'In Person','Picked Up','2026-09-13:10:00', NULL,          '2026-09-13:12:00', 0,0,0,0, 0,0,   0),
  (1024, 5, 'Online',   'Cancelled','2026-09-17:10:30', '2026-09-17:11:00', NULL,          0,0,0,0, 0,0, 250),
  (1025, 5, 'Online',   'Picked Up','2026-09-21:11:00', NULL,          '2026-09-21:13:00', 0,0,0,0, 4,0,   0);

INSERT INTO order_line(order_number, line_no, item_name, quantity, unit_price_cents) VALUES
  (1001,1,'Dragon Club',1,950),            (1001,2,'Dragon Fire Espresso',1,325),
  (1002,1,'Hobbit Melt',2,875),            (1002,2,'Iced Dorc Tea',1,375),
  (1003,1,'Mount Doom Mocha',2,475),
  (1004,1,'Sorcerer''s Veggie Wrap',1,825),(1004,2,'Lemon Elixir',1,395),
  (1005,1,'Timmy''s Chai Latte',1,450),
  (1006,1,'Mount Doom Mocha',2,475),
  (1007,1,'Dragon Club',2,950),
  (1008,1,'Frosty Dragon Cold Brew',1,450),(1008,2,'Lemon Elixir',1,395),
  (1009,1,'Hobbit Melt',1,875),
  (1010,1,'Timmy''s Chai Latte',2,450),    (1010,2,'Sorcerer''s Veggie Wrap',1,825),
  (1011,1,'Sorcerer''s Veggie Wrap',1,825),(1011,2,'Dragon Fire Espresso',1,325),
  (1012,1,'Iced Dorc Tea',3,375),
  (1013,1,'Dragon Club',1,950),            (1013,2,'Harold''s Hot Chocolate',1,425),
  (1014,1,'Mount Doom Mocha',1,475),       (1014,2,'Lemon Elixir',1,395),
  (1015,1,'Hobbit Melt',2,875),
  (1016,1,'Hobbit Melt',1,875),            (1016,2,'Frosty Dragon Cold Brew',1,450),
  (1017,1,'Timmy''s Chai Latte',1,450),    (1017,2,'Dragon Fire Espresso',1,325),
  (1018,1,'Dragon Club',1,950),            (1018,2,'Sorcerer''s Veggie Wrap',1,825),
  (1019,1,'Lemon Elixir',2,395),
  (1020,1,'Harold''s Hot Chocolate',1,425),(1020,2,'Iced Dorc Tea',1,375),
  (1021,1,'Dragon Club',2,950),            (1021,2,'Mount Doom Mocha',1,475),
  (1022,1,'Sorcerer''s Veggie Wrap',1,825),
  (1023,1,'Dragon Fire Espresso',2,325),
  (1024,1,'Frosty Dragon Cold Brew',2,450),
  (1025,1,'Hobbit Melt',1,875),            (1025,2,'Lemon Elixir',1,395);

UPDATE orders SET subtotal_cents =
  (SELECT COALESCE(SUM(quantity * unit_price_cents),0) FROM order_line l
   WHERE l.order_number = orders.order_number);

UPDATE orders SET tax_cents = (subtotal_cents * 15 + 50) / 100;

UPDATE orders SET final_total_cents = subtotal_cents + tax_cents;

UPDATE orders SET amount_charged_cents =
  MAX(0, final_total_cents - points_used * 100 - credit_used_cents);

UPDATE orders SET points_earned =
  CASE WHEN status = 'Cancelled' OR points_used > 0 THEN 0
       ELSE amount_charged_cents / 300 END;

INSERT INTO payment_transaction(order_number, type, amount_cents, method, occured_at)
SELECT order_number, 'Payment', amount_charged_cents, 'Dragon Credit Card', placed_at
FROM orders;

INSERT INTO payment_transaction(order_number, type, amount_cents, method, occured_at)
SELECT order_number, 'Refund', amount_charged_cents, 'Dragon Credit Card', cancelled_at
FROM orders WHERE status = 'Cancelled';

UPDATE orders SET payment_status = 'Refunded' WHERE status = 'Cancelled';

UPDATE customer SET
  loyalty_points = loyalty_points +
    (SELECT COALESCE(SUM(CASE WHEN o.status = 'Picked Up'
                              THEN o.points_earned - o.points_used ELSE 0 END), 0)
     FROM orders o WHERE o.customer_id = customer.user_id),
  account_credit_cents = account_credit_cents +
    (SELECT COALESCE(SUM(CASE WHEN o.status = 'Picked Up'  THEN -o.credit_used_cents
                              WHEN o.status = 'Cancelled'  THEN  o.amount_charged_cents
                              ELSE 0 END), 0)
     FROM orders o WHERE o.customer_id = customer.user_id);

