#include "bowling_frame.h"
#include <random>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
	score1_ = 0;
	score2_ = 0;
	strike_ = false;
	spare_ = false;
	frame_num_ = fnum;
	frame_score_ = 0;

	next_frame_ = NULL;
	prev_frame_ = NULL;

}

Bowling_Frame::~Bowling_Frame() = default;

Bowling_Frame* Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame( Bowling_Frame * new_frame ) { next_frame_ = new_frame; }

Bowling_Frame* Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame( Bowling_Frame * new_frame ) { prev_frame_ = new_frame; }

int Bowling_Frame::score1()				{ return score1_; }
void Bowling_Frame::score1( int score )	{ score1_ = score; }

int Bowling_Frame::score2()				{ return score2_; }
void Bowling_Frame::score2( int score )	{ score2_ = score; }

bool Bowling_Frame::strike() 			{ return strike_; }
void Bowling_Frame::strike(bool value )	{ strike_ = value; }

bool Bowling_Frame::spare() 			{ return spare_; }
void Bowling_Frame::spare(bool value )	{ spare_ = value; }

int Bowling_Frame::frame_num()
{
	return frame_num_;
}

int Bowling_Frame::frame_score()
{
	return frame_score_; 
}

static int roll_pins(int pins_left)
{
    std::uniform_int_distribution<int> distribution(0, pins_left);
    return distribution(rng);
}

void Bowling_Frame::update_scores()
{
    const bool last_frame = (frame_num_ == 10);

    if (!roll_one_)
    {
        score1_ = roll_pins(10);
        roll_one_ = true;
        strike_ = (score1_ == 10);
    }
    else if (!roll_two_ && (!strike_ || last_frame))
    {
        // A strike resets the pins before the second roll in frame 10.
        score2_ = roll_pins(strike_ ? 10 : 10 - score1_);
        roll_two_ = true;
        spare_ = !strike_ && (score1_ + score2_ == 10);
    }
    else if (last_frame && !roll_three_ && (strike_ || spare_))
    {
        // A spare or a second-roll strike gives the third roll a fresh rack.
        int pins_left = (spare_ || score2_ == 10) ? 10 : 10 - score2_;
        score3_ = roll_pins(pins_left);
        roll_three_ = true;
    }
    else if (next_frame_)
    {
        // This frame is done rolling. Take the next roll in a later frame.
        next_frame_->update_scores();
    }

    // Recalculate on the way back through the list as bonus rolls arrive.
    frame_score_ = score1_ + score2_ + score3_;

    if (next_frame_ && (strike_ || spare_))
    {
        // A spare uses the next roll. A strike uses the next two rolls.
        frame_score_ += next_frame_->score1_;

        if (strike_)
        {
            if (next_frame_->strike_ && next_frame_->next_frame_)
            {
                // A strike before frame 10 has no second roll.
                frame_score_ += next_frame_->next_frame_->score1_;
            }
            else
            {
                frame_score_ += next_frame_->score2_;
            }
        }
    }
}


