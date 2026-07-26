#pragma once

enum class OrderType
{
    Buy,
    Sell
};

enum class OrderStatus
{
    Cancelled,
    PartiallyFilled,
    Filled,
    Open
};
