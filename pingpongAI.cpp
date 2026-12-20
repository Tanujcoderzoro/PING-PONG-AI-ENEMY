#include<iostream>
#include<bits/stdc++.h>
#include<SFML/Audio.hpp>
#include<SFML/Graphics.hpp>
#include<cmath>
#include<fstream>
#include <filesystem>

#include <string>
float predictHitY(const sf::CircleShape& ball, const sf::Vector2f& vel)
{
    constexpr float paddleContactX = 750.f;
    constexpr float topY = 20.f;
    constexpr float travelRange = 560.f; 

    if (vel.x <= 0.f)
        return ball.getPosition().y;

    float timeToPaddle =  (paddleContactX - ball.getPosition().x) / vel.x;

    float projectedY = ball.getPosition().y + vel.y * timeToPaddle;

  float reflected = std::fmod(projectedY - topY, 2.f * travelRange);

    if (reflected < 0.f)
        reflected += 2.f * travelRange;

    if (reflected > travelRange)
        reflected = 2.f * travelRange - reflected;

    return topY + reflected;
}
std::string predictAction(float ballX, float ballY,
                          float velocityX, float velocityY,
                          float paddleY, float predictedHitY)
{
    if (predictedHitY <= 246.59f)
    {
        if (paddleY <= 33.f)
        {
            if (predictedHitY <= 64.52f)
                return "UP";
            else if (predictedHitY <= 107.21f)
            {
                if (paddleY <= 25.f)
                    return "STAY";
                else
                    return "STAY";
            }
            else
            {
                if (ballY <= 121.f)
                    return "DOWN";
                else
                    return "DOWN";
            }
        }
        else
        {
            if (predictedHitY <= 100.88f)
            {
                if (paddleY <= 41.f)
                {
                    if (predictedHitY <= 78.12f)
                        return "UP";
                    else
                        return "UP";
                }
                else
                {
                    if (predictedHitY <= 98.22f)
                        return "UP";
                    else
                        return "UP";
                }
            }
            else
            {
                if (paddleY <= 129.f)
                {
                    if (predictedHitY <= 176.04f)
                        return "STAY";
                    else
                        return "DOWN";
                }
                else
                {
                    if (ballY <= 185.f)
                        return "UP";
                    else
                        return "UP";
                }
            }
        }
    }
    else
    {
        if (paddleY <= 281.f)
        {
            if (predictedHitY <= 274.24f)
            {
                if (paddleY <= 169.f)
                {
                    if (paddleY <= 149.f)
                        return "DOWN";
                    else
                        return "DOWN";
                }
                else
                {
                    if (paddleY <= 217.f)
                        return "STAY";
                    else
                        return "UP";
                }
            }
            else
            {
                if (paddleY <= 233.f)
                {
                    if (paddleY <= 215.f)
                        return "DOWN";
                    else
                        return "DOWN";
                }
                else
                {
                    if (predictedHitY <= 350.76f)
                        return "STAY";
                    else
                        return "DOWN";
                }
            }
        }
        else
        {
            if (predictedHitY <= 410.28f)
            {
                if (paddleY <= 345.f)
                {
                    if (predictedHitY <= 349.06f)
                        return "UP";
                    else
                        return "STAY";
                }
                else
                {
                    if (paddleY <= 348.f)
                        return "UP";
                    else
                        return "UP";
                }
            }
            else
            {
                if (paddleY <= 353.f)
                {
                    if (predictedHitY <= 420.94f)
                        return "STAY";
                    else
                        return "DOWN";
                }
                else
                {
                    if (predictedHitY <= 504.38f)
                        return "UP";
                    else
                        return "STAY";
                }
            }
        }
    }
}
int main()
 
{
  bool paused=true;   
  float hit;

    sf::RenderWindow window (sf::VideoMode({800,600}),"PINGPONG");
    window.setFramerateLimit(60);
    unsigned int SCORE1=0;
    unsigned int SCORE2=0;
    unsigned int score=0;
    sf::Texture tex;
    if(!tex.loadFromFile("court.png"))
    {
        return -1;
    }
    sf::Sprite spr(tex);

    sf::Font font;
    if(!font.openFromFile("Roboto_Condensed-Bold.ttf"))
    {
      return -1;
    }
    sf::Text text(font);
     text.setString("PLAYER :"+std::to_string(SCORE1));
    text.setPosition({200,15});

     sf::SoundBuffer buffer;
     if(!buffer.loadFromFile("c:\\Users\\Acer\\Downloads\\mixkit-game-ball-tap-2073.wav"))
     {
        return -1;
     }
     sf::Sound sound(buffer);

    sf::Text text1(font);
    
    text1.setString("AI:"+std::to_string(SCORE2));
    text1.setPosition({500,15});

    
sf::CircleShape circle(20);
circle.setOrigin({20,20});
circle.setFillColor(sf::Color::Yellow);
circle.setPosition({400,300});
sf::Vector2f vel={6.0f,2.0f};
sf::RectangleShape rect1({30,150});

rect1.setPosition({0,225});
rect1.setFillColor(sf::Color(255,140,0));
std::string action="STAY";

sf::RectangleShape rect2({30,140});

rect2.setPosition({770,225});
rect2.setFillColor(sf::Color(0,220,225));

while(window.isOpen())
{
  hit=predictHitY(circle,vel)   ;
    while(const std::optional event=window.pollEvent())
    {
        
     if(event->is<sf::Event::Closed>())
     {
        window.close();
     }
    }
    if(paused){
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))rect1.move({0,-5});
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))rect1.move({0,5});

    if(vel.x>0.f)
    {
         action = predictAction(
    circle.getPosition().x,
    circle.getPosition().y,
    vel.x,
    vel.y,
    rect2.getPosition().y,
    hit
);

    }
    else 
    {
        action="STAY";
    }
if (action == "UP")
    rect2.move({0.f, -8.f});
else if (action == "DOWN")
    rect2.move({0.f, 8.0f});

    if(rect1.getPosition().y<=0) rect1.setPosition({0,0});
    if(rect1.getPosition().y+150>=600)rect1.setPosition({0,450});
    if(rect2.getPosition().y<=0)rect2.setPosition({770,0});
    if(rect2.getPosition().y+150>600)rect2.setPosition({770,450});
   

   
    if(circle.getPosition().y-20<=0 || circle.getPosition().y+20>=600)
    {
        
        vel.y=-vel.y;
    }
    if(circle.getPosition().x-20<=0)
    {
       SCORE1++;
       score++;
       text.setString("PLAYER 1:"+std::to_string(SCORE1));
       rect1.setPosition({0,225});
       rect2.setPosition({770,225});

       circle.setPosition({400,300});
       vel.x=6.0f;
       vel.y=2.0f;
    }     
    if(circle.getPosition().x+20>=800)
    {
       SCORE2++;
       
       text1.setString("PLAYER 2:"+std::to_string(SCORE2));
       score++;
       rect1.setPosition({0,225});
       rect2.setPosition({770,225});
       circle.setPosition({400,300});
        vel.x=-6.0f;
       vel.y=-2.0f;
    }
     
    if(circle.getGlobalBounds().findIntersection(rect1.getGlobalBounds()))
    {
        if(vel.x<0)vel.x=-vel.x+0.5f;
       
        sound.play();
    }
      if(circle.getGlobalBounds().findIntersection(rect2.getGlobalBounds()))
    {
        if(vel.x>0)vel.x=-vel.x-0.5f;
        sound.play();
    }
    if(score==5)
    {
        window.close();
    }
    circle.move({vel.x,vel.y});

    window.clear();
    window.draw(spr);
    window.draw(circle);
    window.draw(text);
    window.draw(text1);
    window.draw(rect1);
    window.draw(rect2);
    window.display();
}


}
return 0;
}
 