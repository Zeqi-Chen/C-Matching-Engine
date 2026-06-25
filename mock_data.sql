-- Database layout designed for end-of-day order tracking
CREATE TABLE IF NOT EXISTS order_history (
    order_id INT PRIMARY KEY,
    symbol VARCHAR(10) NOT NULL,
    order_type VARCHAR(4) NOT NULL, -- 'BUY' or 'SELL'
    price DECIMAL(10, 2) NOT NULL,
    quantity INT NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);