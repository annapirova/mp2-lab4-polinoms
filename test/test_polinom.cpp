#include <gtest.h>
#include "polinom.h"
#include "monom.h"
// тесты мономов и полиномов

//class polyTest : public testing::Test {
//protected:
//	polynom p1;
//	polynom p2;
//	polynom pem;
//	polynom psum;
//	polynom pmul;
//	polynom pf;
//	Monom m;
//public:
//	polyTest() : p1(), p2(), psum(), pmul(), pem(){
//		Monom m1_2(2, 1, 2, 3);
//		Monom m1_1(1, 1, 2, 3);
//		Monom m1_res_sum(3, 1, 2, 3);
//		Monom ml1(1, 1 ,1 ,1);
//		Monom ml2(1, 2, 2, 1);
//		Monom ml3(1, 2, 3, 1);
//		Monom msum(3, 1, 2, 3);
//		m = Monom(1, 1, 1, 1);
//		p1.add(m1_1);
//		p2.add(m1_2);
//		psum.add(msum);
//		pf.add(ml1);
//		
//
//	}
//
//};
//
//TEST_F(polyTest, can_creat_poly) {
//	ASSERT_NO_THROW(polynom());
//}
//
//TEST_F(polyTest, can_add) {
//	ASSERT_NO_THROW(pf);
//}
//
//TEST_F(polyTest, can_copy) {
//	ASSERT_NO_THROW(polynom(pem));
//
//}
//
//
//TEST_F(polyTest, copied_poly_has_its_own_memorie) {
//	polynom pn(pem);
//	pem.clear();
//	EXPECT_FALSE(pn.isclear());
//}
//
//TEST_F(polyTest, copied_is_equel_to_source) {
//	pf.add(m);
//	const polynom pn(pf);
//	EXPECT_EQ(pf, pn);
//}
//TEST_F(polyTest)


class PolyTest : public testing::Test {
protected:
    polynom p1;
    polynom p2;
    polynom p3;
    polynom pem;
    polynom psum;
    polynom pmul;

    Monom m111;
    Monom m122;
    Monom m231;
    Monom m123;
    Monom m456;
    Monom mx1, my1, mx2, mz2;

    Monom zeroMonom;

    PolyTest() {
        m111 = Monom(1, 1, 1, 1);     
        m122 = Monom(2, 1, 2, 2);     
        m231 = Monom(3, 2, 3, 1);     
        m123 = Monom(1, 1, 2, 3);     
        m456 = Monom(5, 4, 5, 6);    
        zeroMonom = Monom(0, 1, 2, 3);

        mx1 = Monom(2, 1, 0, 0);  // 2*x
        my1 = Monom(3, 0, 1, 0);  // 3*y
        mx2 = Monom(4, 1, 0, 0);  // 4*x
        mz2 = Monom(5, 0, 0, 1);  // 5*z

        p1.add(m111);
        p1.add(m122);

        p2.add(m231);
        p2.add(m123);

        // Полином для умножения
        p3.add(m111);
        p3.add(m122);
    }
};

TEST_F(PolyTest, CanCreateEmptyPoly) {
    ASSERT_NO_THROW(polynom());
}

TEST_F(PolyTest, CanAddMonom) {
    polynom temp;
    ASSERT_NO_THROW(temp.add(m111));
     EXPECT_FALSE(temp.isClear());
}

TEST_F(PolyTest, CanCopyPoly) {
    pem.add(m111);
    ASSERT_NO_THROW(polynom pn(pem));
}

TEST_F(PolyTest, CopiedPolyHasItsOwnMemory) {
    pem.add(m111);
    polynom pn(pem);
    pem.clear();
    EXPECT_FALSE(pn.isClear());
}

// Тесты сложения
TEST_F(PolyTest, CanAddTwoPolynomials) {
    polynom result;
    ASSERT_NO_THROW(result = p1 + p2);
}

TEST_F(PolyTest, AdditionOfEmptyPolynomials) {
    polynom empty1, empty2;
    polynom result = empty1 + empty2;

     EXPECT_TRUE(result.isClear());
}

TEST_F(PolyTest, AdditionWithEmptyPolynomial) {
    polynom empty;
    polynom result = p1 + empty;
    EXPECT_EQ(result, p1);
}

TEST_F(PolyTest, AdditionOfSimilarMonomials) {
    // p4: 2*x*y²*z² + 3*x*y²*z² = 5*x*y²*z²
    Monom m1(2, 1, 2, 2);
    Monom m2(3, 1, 2, 2);
    Monom h(5, 1, 2, 2);
    polynom p4, p5;
    p4.add(m1);
    p5.add(m2);

    polynom result = p4 + p5;
    polynom exp;
    exp.add(h);
    EXPECT_EQ(exp, result);
    
}

// Тесты умножения
TEST_F(PolyTest, CanMultiplyTwoPolynomials) {
    ASSERT_NO_THROW(p1 * p2);
    polynom result = p1 * p2;
    polynom expected;

    Monom term1(1 * 3, 1 + 2, 1 + 3, 1 + 1);  // 3*x³*y⁴*z²
    expected.add(term1);
    Monom term2(1 * 1, 1 + 1, 1 + 2, 1 + 3);  // 1*x²*y³*z⁴
    expected.add(term2);
    Monom term3(2 * 3, 1 + 2, 2 + 3, 2 + 1);  // 6*x³*y⁵*z³
    expected.add(term3);
    Monom term4(2 * 1, 1 + 1, 2 + 2, 2 + 3);  // 2*x²*y⁴*z⁵
    expected.add(term4);
    
    
   

    EXPECT_EQ(expected, result);
}

TEST_F(PolyTest, MultiplicationByEmptyPolynomial) {
    polynom empty;
    polynom result1 = p1 * empty;
    polynom result2 = empty * p1;


     EXPECT_TRUE(result1.isClear());
     EXPECT_TRUE(result2.isClear());
}

TEST_F(PolyTest, MultiplicationBySingleMonomPolynomial) {
    // p4: 2*x*y*z
    // p5: 3*x²*y³*z
    // Результат: 6*x³*y⁴*z²
    Monom m1(2, 1, 1, 1);
    Monom m2(3, 2, 3, 1), m3(6, 3, 4, 2);

    polynom p4, p5;
    p4.add(m1);
    p5.add(m2);
    polynom res;
    res.add(m3);

    polynom result = p4 * p5;


    EXPECT_EQ(res, result);
}



TEST_F(PolyTest, MultiplicationWithZeroCoefficient) {
    polynom p4;
    p4.add(zeroMonom);

    polynom result = p4 * p1;
    EXPECT_TRUE(result.isClear());
}

// Упрощенный тест сложения
TEST_F(PolyTest, SimpleAdditionTest) {
    Monom m1(2, 1, 0, 0);
    Monom m2(3, 1, 0, 0);
    polynom p4, p5, res;
    p4.add(m1);
    p5.add(m2);
    res.add(Monom(5, 1, 0, 0));

    ASSERT_NO_THROW(p4 + p5);
    polynom result = p4 + p5;
    EXPECT_EQ(res, result);
}

TEST_F(PolyTest, SimpleMultiplicationTest) {
    // Простой тест: (2*x) * (3*y) = 6*x*y
    Monom m1(2, 1, 0, 0);  // 2*x
    Monom m2(3, 0, 1, 0);  // 3*y
    polynom p4, p5;
    p4.add(m1);
    p5.add(m2);
    polynom exp;
    exp.add(Monom(6, 1, 1, 0));

    polynom result = p4 * p5;

    ASSERT_NO_THROW(p4 * p5);
    EXPECT_EQ(exp, result);
}

TEST_F(PolyTest, ChainOperations) {
    polynom sum = p1 + p2;
    polynom result = sum * p3;


    ASSERT_NO_THROW(p1 + p2);
    ASSERT_NO_THROW(sum * p3);
}

// Тесты для работы с мономами напрямую
TEST_F(PolyTest, CanCreateMonom) {
    Monom m;
    ASSERT_NO_THROW(Monom m(1, 2, 3, 4));
}

TEST_F(PolyTest, MonomMultiplication) {
    Monom m1(2, 1, 2, 3);
    Monom m2(3, 4, 5, 6);
    Monom mres(6, 5, 7, 9);

    EXPECT_TRUE(mres == m1 * m2);
}

