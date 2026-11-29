#include "core/OrderedRBNode.h"

#include <QTest>
#include <vector>

class TestOrderedRBTree : public QObject {
    Q_OBJECT

    using IntTree = OrderedRBTree<OrderedRBMemTree<int>>;

  private slots:
    void insertAndAccess() {
        IntTree tree;
        QCOMPARE(tree.size(), 0u);

        QVERIFY(tree.insert(10, 0));
        QVERIFY(tree.insert(30, 1));
        QVERIFY(tree.insert(20, 1));
        QVERIFY(tree.insert(5, 0));
        tree.checkValid();

        QCOMPARE(tree.size(), 4u);
        QCOMPARE(tree[0], 5);
        QCOMPARE(tree[1], 10);
        QCOMPARE(tree[2], 20);
        QCOMPARE(tree[3], 30);
    }

    void removePreservesOrderAndInvariants() {
        IntTree tree;
        std::vector<int> expected;

        for (int i = 0; i < 50; ++i) {
            const int pos = (i * 7) % (i + 1);
            QVERIFY(tree.insert(i, pos));
            expected.insert(expected.begin() + pos, i);
            tree.checkValid();
        }

        QCOMPARE(tree.size(), static_cast<unsigned int>(expected.size()));
        QVERIFY(!tree.remove(-1));
        QVERIFY(!tree.remove(50));

        for (int step = 0; step < 50; ++step) {
            const int pos = (step * 13) % static_cast<int>(expected.size());
            QVERIFY(tree.remove(pos));
            expected.erase(expected.begin() + pos);
            tree.checkValid();

            QCOMPARE(tree.size(), static_cast<unsigned int>(expected.size()));
            for (size_t j = 0; j < expected.size(); ++j)
                QCOMPARE(tree[static_cast<int>(j)], expected[j]);
        }
    }

    void clearAndReuse() {
        IntTree tree;
        for (int i = 0; i < 20; ++i)
            QVERIFY(tree.insert(i, i));
        QVERIFY(tree.clear());
        QCOMPARE(tree.size(), 0u);
        tree.checkValid();

        QVERIFY(tree.insert(42, 0));
        QCOMPARE(tree.size(), 1u);
        QCOMPARE(tree[0], 42);
        tree.checkValid();
    }
};

QTEST_APPLESS_MAIN(TestOrderedRBTree)
#include "test_orderedrbtree.moc"
