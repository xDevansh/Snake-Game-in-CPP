#include<iostream>
#include<deque>

//defining a struct to represent a coordinate on the screen. 
struct Point{
    int x{};
    int y{};

    //generalised and overloaded '==' operator to check whether two Points are equal i.e overlapping
    bool operator==(const Point& other) const
    {
        return x==other.x && y==other.y;
    }
};

enum class Direction{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Snake
{   
    private:

        std::deque<Point> body;
        Direction currentDir;

    public:
        Snake(int startX,int startY)
        {
            body.push_front({startX,startY});
            //ssetting default direction as right
            currentDir=Direction::RIGHT;
        }

        //DIRECTION:change direction method with a safety check to avoid 180 degree turns
        void changeDirection(Direction newDir)
        {
            if (currentDir == Direction::UP && newDir == Direction::DOWN) 
                return;
            if (currentDir == Direction::LEFT && newDir == Direction::RIGHT) 
                return;
            if (currentDir == Direction::RIGHT && newDir == Direction::LEFT) 
                return;
            if (currentDir == Direction::DOWN && newDir == Direction::UP) 
                return;

            currentDir=newDir;
        }

        //MOVE:move the body/update the coordinates
        //if grow false->shift tail
        //if grow true->keep tail same
        void move(bool grow=false)
        {
            //getting current head pos
            Point newHead=body.front();

            //calculate new head position
            //y axis iss inverted hence up-> 'y--'
            switch(currentDir)
            {
                case Direction::UP:
                {
                    newHead.y--;
                    break;
                }
                case Direction::DOWN:
                {
                    newHead.y++;
                    break;
                }
                case Direction::LEFT:
                {
                    newHead.x--;
                    break;
                }
                case Direction::RIGHT:
                {
                    newHead.x++;
                    break;
                }
            }

            //add the new head
            body.push_front(newHead);

            //handling tail
            if(!grow) //if not growing remove the tail
            {
                body.pop_back();
            }
                
        }

        //getter: to send the snake body, to draw it
        const std::deque<Point>& getBody() const
        {
            return body;
        }

};
    