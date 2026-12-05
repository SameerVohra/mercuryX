#include<bits/stdc++.h>
#include <iomanip>
#include <ctime>
#include "order.h"
using namespace std;

Order::Order(int id, int price, int qty, const std::string& ticker, OrderType type)
    : id(id),
      price(price),
      orgQty(qty),
      orgPrice(price),
      remQty(qty),
      ticker(ticker),
      timestamp(std::chrono::system_clock::now()),
      type(type),
      status(OrderStatus::Open)
{
}


int Order::getId() const {
    return id;
}

int Order::getPrice() const{
    return price;
}

int Order::getRemainingQty() const{
    return remQty;
}

const std::string& Order::getTicker() const{
    return ticker;
}

OrderType Order::getType() const{
    return type;
}

OrderStatus Order::getStatus() const{
    return status;
}

std::chrono::system_clock::time_point Order::getTimestamp() const{
    return timestamp;
}

bool Order::applyFill(int filledQty){
    if(filledQty<=0) return false;
    if(this->status==OrderStatus::Cancelled || this->status==OrderStatus::Filled) return false;
    if(filledQty>this->remQty){
        return false;
    }
    else if(this->remQty==filledQty){
        this->remQty = 0;
        this->status = OrderStatus::Filled;
    }
    else{
        this->remQty = this->remQty-filledQty;
        this->status = OrderStatus::PartiallyFilled;
    }

    return true;
}

bool Order::cancel(){
    if(this->status==OrderStatus::Cancelled || this->status==OrderStatus::Filled) return false;
    else{
        this->status=OrderStatus::Cancelled;
    }
    return true;
}

void Order::print() const{
    cout << "Order ID: " << this->id << endl;
    cout << "Ticker: " << this->ticker << endl;
    cout << "Price" << this->price << endl;
    cout << "Order Quantity: " << this->orgQty << endl;
    cout << "Remaining Quantity: " << this->remQty << endl;
    std::time_t orderTime = std::chrono::system_clock::to_time_t(this->timestamp);

    cout << "Order Time: " << std::put_time(std::localtime(&orderTime), "%Y-%m-%d %H:%M:%S") << endl;

    cout << "Order Type: ";
    if(this->type == OrderType::Buy) cout << "Buy" << endl;
    else cout << "Sell" << endl;

    cout << "Order Status: ";
    if(this->status == OrderStatus::Cancelled) cout << "Cancelled" << endl;
    else if(this->status == OrderStatus::PartiallyFilled) cout << "Order is partially filled" << endl;
    else if(this->status == OrderStatus::Filled) cout << "Order Completed" << endl;
    else cout << "Order Open" << endl;
}
