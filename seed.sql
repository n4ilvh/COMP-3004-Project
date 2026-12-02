PRAGMA foreign_keys = ON;

INSERT INTO user VALUES
    (1, 'aarcher',        'Alice Archer',       'Customer'),
    (2, 'bbrightblade',   'Bruno Brightblade',  'Customer'),
    (3, 'cwells',         'Cora Wells',         'Customer'),
    (4, 'dstone',         'Dmitri Stone',       'Customer'),
    (5, 'efrost',         'Elena Frost',        'Customer'),
    (6, 'tortoise',       'Timmy Tortoise',     'Kitchen'),
    (7, 'kkettle',        'Kira Kettle',        'Kitchen'),
    (8, 'hhare',          'Harold Hare',        'Cashier'),
    (9, 'rrapid',         'Rosa Rapid',         'Cashier'),
    (10,'mmoss',          'Magnus Moss',        'Manager'),
    (11,'ssysop',         'Sage Syssop',        'Admin');

INSERT INTO customer VALUES
    (1, 'LP-100001', 'alice.archer@hintonville.ca', '12 Elm Lane, Hintonville', 10, 500),
    (2, 'LP-100002', 'bruno.b@hintonville.ca', '48 Orchard Road, Hintonville', 15, 800),
    (3, 'LP-100003', 'cora.wells@hintonville.ca', '7 Mill Street, Hintonville', 12, 600),
    (4, 'LP-100004', 'd.stone@hintonville.ca', '301 Quarry Way, Hintonville', 8, 1000),
    (5, 'LP-100005', 'elena.frost@hintonville.ca', '90 Galcier Court, Hintonville', 5, 1200);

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
