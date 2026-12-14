#include "Liquidity.h"

int main()
{
    Liquidity<LiquidityType::BID> bid(4, 100);

    bid.update(400, LiquidityInfo{4});
    bid.update(500, LiquidityInfo{5});

    {
        auto l0 = bid[0];
        auto p0 = bid.getPriceFromOffset(0);

        if (l0 != 0 || p0 != Price(600))
            return 1;

        auto l1 = bid[1];
        auto p1 = bid.getPriceFromOffset(1);

        if (l1 != 5 || p1 != Price(500))
            return 1;

        auto l2 = bid[2];
        auto p2 = bid.getPriceFromOffset(2);

        if (l2 != 4 || p2 != Price(400))
            return 1;

        auto l3 = bid[3];
        auto p3 = bid.getPriceFromOffset(3);

        if (l3 != 0 || p3 != Price(300))
            return 1;
    }

    bid.update(200, LiquidityInfo{2});

    {
        auto l0 = bid[0];
        auto p0 = bid.getPriceFromOffset(0);

        if (l0 != 5 || p0 != Price(500))
            return 1;

        auto l1 = bid[1];
        auto p1 = bid.getPriceFromOffset(1);

        if (l1 != 4 || p1 != Price(400))
            return 1;

        auto l2 = bid[2];
        auto p2 = bid.getPriceFromOffset(2);

        if (l2 != 0 || p2 != Price(300))
            return 1;
        
        auto l3 = bid[3];
        auto p3 = bid.getPriceFromOffset(3);

        if (l3 != 2 || p3 != Price(200))
            return 1;
    }

    bid.update(100, LiquidityInfo{1});
    
    {
        auto l0 = bid[0];
        auto p0 = bid.getPriceFromOffset(0);

        if (l0 != 5 || p0 != Price(500))
            return 1;

        auto l1 = bid[1];
        auto p1 = bid.getPriceFromOffset(1);

        if (l1 != 4 || p1 != Price(400))
            return 1;

        auto l2 = bid[2];
        auto p2 = bid.getPriceFromOffset(2);

        if (l2 != 0 || p2 != Price(300))
            return 1;
        
        auto l3 = bid[3];
        auto p3 = bid.getPriceFromOffset(3);

        if (l3 != 2 || p3 != Price(200))
            return 1;
    }

    bid.update(600, LiquidityInfo{6});

    {
        auto l0 = bid[0];
        auto p0 = bid.getPriceFromOffset(0);

        if (l0 != 6 || p0 != Price(600))
            return 1;

        auto l1 = bid[1];
        auto p1 = bid.getPriceFromOffset(1);

        if (l1 != 5 || p1 != Price(500))
            return 1;

        auto l2 = bid[2];
        auto p2 = bid.getPriceFromOffset(2);

        if (l2 != 4 || p2 != Price(400))
            return 1;

        auto l3 = bid[3];
        auto p3 = bid.getPriceFromOffset(3);

        if (l3 != 0 || p3 != Price(300))
            return 1;
    }

    bid.update(1000, LiquidityInfo{10});

    {
        auto l0 = bid[0];
        auto p0 = bid.getPriceFromOffset(0);

        if (l0 != 0 || p0 != Price(1200))
            return 1;

        auto l1 = bid[1];
        auto p1 = bid.getPriceFromOffset(1);

        if (l1 != 0 || p1 != Price(1100))
            return 1;

        auto l2 = bid[2];
        auto p2 = bid.getPriceFromOffset(2);

        if (l2 != 10 || p2 != Price(1000))
            return 1;

        auto l3 = bid[3];
        auto p3 = bid.getPriceFromOffset(3);

        if (l3 != 0 || p3 != Price(900))
            return 1;
    }

    LiquiditySnapshot<2,LiquidityType::BID> snapshot;
    bid.getSnapshot(snapshot);

    {
        auto l0 = snapshot[0];
        auto p0 = snapshot.getPriceAt(0);

        if (l0 != 10 || p0 != Price(1000))
            return 1;

        auto l1 = snapshot[1];
        auto p1 = snapshot.getPriceAt(1);

        if (l1 != 0 || p1 != Price(900))
            return 1;
    }


    Liquidity<LiquidityType::ASK> ask(4, 100);
    ask.update(700, LiquidityInfo{7});

    {
        auto l0 = ask[0];
        auto p0 = ask.getPriceFromOffset(0);

        if (l0 != 0 || p0 != Price(500))
            return 1;

        auto l1 = ask[1];
        auto p1 = ask.getPriceFromOffset(1);

        if (l1 != 0 || p1 != Price(600))
            return 1;

        auto l2 = ask[2];
        auto p2 = ask.getPriceFromOffset(2);

        if (l2 != 7 || p2 != Price(700))
            return 1;

        auto l3 = ask[3];
        auto p3 = ask.getPriceFromOffset(3);

        if (l3 != 0 || p3 != Price(800))
            return 1;
    }

    ask.update(800, LiquidityInfo{8});
    
    {
        auto l0 = ask[0];
        auto p0 = ask.getPriceFromOffset(0);

        if (l0 != 0 || p0 != Price(500))
            return 1;

        auto l1 = ask[1];
        auto p1 = ask.getPriceFromOffset(1);

        if (l1 != 0 || p1 != Price(600))
            return 1;

        auto l2 = ask[2];
        auto p2 = ask.getPriceFromOffset(2);

        if (l2 != 7 || p2 != Price(700))
            return 1;

        auto l3 = ask[3];
        auto p3 = ask.getPriceFromOffset(3);

        if (l3 != 8 || p3 != Price(800))
            return 1;
    }

    ask.update(900, LiquidityInfo{9});
    
    {
        auto l0 = ask[0];
        auto p0 = ask.getPriceFromOffset(0);

        if (l0 != 0 || p0 != Price(600))
            return 1;

        auto l1 = ask[1];
        auto p1 = ask.getPriceFromOffset(1);

        if (l1 != 7 || p1 != Price(700))
            return 1;

        auto l2 = ask[2];
        auto p2 = ask.getPriceFromOffset(2);

        if (l2 != 8 || p2 != Price(800))
            return 1;

        auto l3 = ask[3];
        auto p3 = ask.getPriceFromOffset(3);

        if (l3 != 9 || p3 != Price(900))
            return 1;
    }

    ask.update(600, LiquidityInfo{6});

    {
        auto l0 = ask[0];
        auto p0 = ask.getPriceFromOffset(0);

        if (l0 != 6 || p0 != Price(600))
            return 1;

        auto l1 = ask[1];
        auto p1 = ask.getPriceFromOffset(1);

        if (l1 != 7 || p1 != Price(700))
            return 1;

        auto l2 = ask[2];
        auto p2 = ask.getPriceFromOffset(2);

        if (l2 != 8 || p2 != Price(800))
            return 1;

        auto l3 = ask[3];
        auto p3 = ask.getPriceFromOffset(3);

        if (l3 != 9 || p3 != Price(900))
            return 1;
    }

    ask.update(500, LiquidityInfo{5});

    {
        auto l0 = ask[0];
        auto p0 = ask.getPriceFromOffset(0);

        if (l0 != 5 || p0 != Price(500))
            return 1;

        auto l1 = ask[1];
        auto p1 = ask.getPriceFromOffset(1);

        if (l1 != 6 || p1 != Price(600))
            return 1;

        auto l2 = ask[2];
        auto p2 = ask.getPriceFromOffset(2);

        if (l2 != 7 || p2 != Price(700))
            return 1;

        auto l3 = ask[3];
        auto p3 = ask.getPriceFromOffset(3);

        if (l3 != 8 || p3 != Price(800))
            return 1;
    }

    ask.update(100, LiquidityInfo{1});

    {
        auto l0 = ask[0];
        auto p0 = ask.getPriceFromOffset(0);

        if (l0 != 0 || p0 != Price(-100))
            return 1;

        auto l1 = ask[1];
        auto p1 = ask.getPriceFromOffset(1);

        if (l1 != 0 || p1 != Price(000))
            return 1;

        auto l2 = ask[2];
        auto p2 = ask.getPriceFromOffset(2);

        if (l2 != 1 || p2 != Price(100))
            return 1;

        auto l3 = ask[3];
        auto p3 = ask.getPriceFromOffset(3);

        if (l3 != 0|| p3 != Price(200))
            return 1;
    }

    ask.update(500, LiquidityInfo{5});

    {
        auto l0 = ask[0];
        auto p0 = ask.getPriceFromOffset(0);

        if (l0 != 0 || p0 != Price(-100))
            return 1;

        auto l1 = ask[1];
        auto p1 = ask.getPriceFromOffset(1);

        if (l1 != 0 || p1 != Price(000))
            return 1;

        auto l2 = ask[2];
        auto p2 = ask.getPriceFromOffset(2);

        if (l2 != 1 || p2 != Price(100))
            return 1;

        auto l3 = ask[3];
        auto p3 = ask.getPriceFromOffset(3);

        if (l3 != 0|| p3 != Price(200))
            return 1;
    }

    LiquiditySnapshot<2, LiquidityType::ASK> asksnapshot;
    ask.getSnapshot(asksnapshot);

    {
        auto l0 = asksnapshot[0];
        auto p0 = asksnapshot.getPriceAt(0);

        if (l0 != 1 || p0 != Price(100))
            return 1;

        auto l1 = asksnapshot[1];
        auto p1 = asksnapshot.getPriceAt(1);

        if (l1 != 0 || p1 != Price(200))
            return 1;
    }

    return 0;
}