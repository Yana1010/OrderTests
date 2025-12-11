#include "order.h"
#include <gtest/gtest.h>

// ---------------- Money ----------------

TEST(MoneyTest, CanCreatePositive) {
    Money m(100);
    EXPECT_EQ(m.cents, 100);
}

TEST(MoneyTest, CannotCreateNegative) {
    EXPECT_THROW(Money(-1), std::invalid_argument);
}

TEST(MoneyTest, AdditionOperator) {
    Money a(100), b(50);
    Money c = a + b;
    EXPECT_EQ(c, Money(150));

    a += b;
    EXPECT_EQ(a, Money(150));
}

TEST(MoneyTest, EqualityOperator) {
    Money a(100), b(100), c(200);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

// ---------------- apply_discount ----------------

TEST(DiscountTest, ZeroPercent) {
    Money m(1000);
    EXPECT_EQ(apply_discount(m, 0), m);
}

TEST(DiscountTest, HundredPercent) {
    Money m(1000);
    EXPECT_EQ(apply_discount(m, 100), Money(0));
}

TEST(DiscountTest, InvalidDiscount) {
    Money m(1000);
    EXPECT_THROW(apply_discount(m, -1), std::invalid_argument);
    EXPECT_THROW(apply_discount(m, 101), std::invalid_argument);
}

TEST(DiscountTest, NonRoundValue) {
    Money m(999);
    EXPECT_EQ(apply_discount(m, 10), Money(899));
}

// ---------------- apply_vat ----------------

TEST(VatTest, ZeroPercent) {
    Money m(1000);
    EXPECT_EQ(apply_vat(m, 0), m);
}

TEST(VatTest, TwentyPercent) {
    Money m(1000);
    EXPECT_EQ(apply_vat(m, 20), Money(1200));
}

TEST(VatTest, InvalidVat) {
    Money m(1000);
    EXPECT_THROW(apply_vat(m, -1), std::invalid_argument);
    EXPECT_THROW(apply_vat(m, 101), std::invalid_argument);
}

// ---------------- Order ----------------

TEST(OrderTest, AddValidItem) {
    Order o;
    OrderItem item{ "SKU1", Money(100), 2 };
    o.add_item(item);
    EXPECT_EQ(o.items_count(), 1);
}

TEST(OrderTest, AddItemWithZeroQuantity) {
    Order o;
    OrderItem item{ "SKU1", Money(100), 0 };
    EXPECT_THROW(o.add_item(item), std::invalid_argument);
}

TEST(OrderTest, SubtotalMultipleItems) {
    Order o;
    o.add_item({ "SKU1", Money(100), 2 }); // 200
    o.add_item({ "SKU2", Money(50), 3 });  // 150
    EXPECT_EQ(o.subtotal(), Money(350));
}

TEST(OrderTest, TotalWithDiscount) {
    Order o;
    o.add_item({ "SKU1", Money(100), 2 }); // 200
    EXPECT_EQ(o.total_with_discount(0), Money(200));
    EXPECT_EQ(o.total_with_discount(50), Money(100));
    EXPECT_EQ(o.total_with_discount(100), Money(0));
}

TEST(OrderTest, TotalWithDiscountAndVat) {
    Order o;
    o.add_item({ "SKU1", Money(100), 2 }); // 200
    EXPECT_EQ(o.total_with_discount_and_vat(50, 20), Money(120)); // 200*0.5=100 +20% = 120
}

TEST(OrderTest, IsValidChecks) {
    Order o;
    EXPECT_FALSE(o.is_valid());

    o.add_item({ "", Money(100), 1 });
    EXPECT_FALSE(o.is_valid());

    o = Order{};
    o.add_item({ "SKU1", Money(0), 1 });
    EXPECT_FALSE(o.is_valid());

    o = Order{};
    o.add_item({ "SKU1", Money(100), 1 });
    EXPECT_TRUE(o.is_valid());
}

// ---------------- Main ----------------

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
