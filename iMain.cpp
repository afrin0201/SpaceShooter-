#include "iGraphics.h"
#include <windows.h>
#include <math.h>
#include <mmsystem.h>
#pragma comment(lib, "Winmm.lib")
#include <string.h>
int bullw = 30;
int bullh = 11;
int obsw = 90;
int obsh = 70;
int game = 0;
int rocketlength = 70;
int rocketwidth = 213;
int background_offset = 0;
int shoot = 0;
int highScore = 0;
int score = 0;
int lives = 5;
int blink = 0;
int blink_per_ms = 50;
int coll_x = 0;
int coll_y = 0;
int coll_active = 0;
int coll_image = 0;
bool sound = true;
char *clashImage[] = {"crush1.bmp", "crush2.bmp", "crush3.bmp", "crush4.bmp", "crush5.bmp", "crush6.bmp", "crush7.bmp", "crush8.bmp", "crush9.bmp", "crush10.bmp"};
char *obstacles[] = {"r1.bmp", "r2.bmp", "r3.bmp", "boss.bmp", "fire.bmp"};
char *background[] = {"row-1-column-1.bmp", "row-1-column-2.bmp", "row-1-column-3.bmp", "row-1-column-4.bmp", "row-1-column-5.bmp", "row-1-column-6.bmp", "row-1-column-7.bmp", "row-1-column-8.bmp", "row-1-column-9.bmp", "row-1-column-10.bmp", "row-1-column-11.bmp", "row-1-column-12.bmp", "row-1-column-13.bmp", "row-1-column-14.bmp", "row-1-column-15.bmp", "row-1-column-16.bmp", "row-1-column-17.bmp", "row-1-column-18.bmp", "row-1-column-19.bmp", "row-1-column-20.bmp", "row-1-column-21.bmp", "row-1-column-22.bmp", "row-1-column-23.bmp", "row-1-column-24.bmp", "row-1-column-25.bmp", "row-1-column-26.bmp", "row-1-column-27.bmp", "row-1-column-28.bmp", "row-1-column-29.bmp", "row-1-column-30.bmp", "row-1-column-31.bmp", "row-1-column-32.bmp", "row-1-column-33.bmp", "row-1-column-34.bmp", "row-1-column-35.bmp", "row-1-column-36.bmp", "row-1-column-37.bmp", "row-1-column-38.bmp", "row-1-column-39.bmp", "row-1-column-40.bmp", "row-1-column-41.bmp", "row-1-column-42.bmp", "row-1-column-43.bmp", "row-1-column-44.bmp", "row-1-column-45.bmp", "row-1-column-46.bmp", "row-1-column-47.bmp", "row-1-column-48.bmp", "row-1-column-49.bmp", "row-1-column-50.bmp", "row-1-column-51.bmp", "row-1-column-52.bmp", "row-1-column-53.bmp", "row-1-column-54.bmp", "row-1-column-55.bmp", "row-1-column-56.bmp", "row-1-column-57.bmp", "row-1-column-58.bmp", "row-1-column-59.bmp", "row-1-column-60.bmp", "row-1-column-61.bmp", "row-1-column-62.bmp", "row-1-column-63.bmp", "row-1-column-64.bmp", "row-1-column-65.bmp", "row-1-column-66.bmp", "row-1-column-67.bmp", "row-1-column-68.bmp", "row-1-column-69.bmp", "row-1-column-70.bmp", "row-1-column-71.bmp", "row-1-column-72.bmp", "row-1-column-73.bmp", "row-1-column-74.bmp", "row-1-column-75.bmp", "row-1-column-76.bmp", "row-1-column-77.bmp", "row-1-column-78.bmp", "row-1-column-79.bmp", "row-1-column-80.bmp", "row-1-column-81.bmp", "row-1-column-82.bmp", "row-1-column-83.bmp", "row-1-column-84.bmp", "row-1-column-85.bmp", "row-1-column-86.bmp", "row-1-column-87.bmp", "row-1-column-88.bmp", "row-1-column-89.bmp", "row-1-column-90.bmp", "row-1-column-91.bmp", "row-1-column-92.bmp", "row-1-column-93.bmp", "row-1-column-94.bmp", "row-1-column-95.bmp", "row-1-column-96.bmp", "row-1-column-97.bmp", "row-1-column-98.bmp", "row-1-column-99.bmp", "row-1-column-100.bmp"};
char *a[] = {"homepage.bmp", "rocket.bmp", "bullet.bmp", "home_2.bmp", "Gameback32", "rsz_11htp.bmp", "soundoff.bmp", "soundon.bmp"};
char *option[] = {"playbuttonpdn.bmp", "info.bmp", "achievement.bmp", "settings.bmp", "menu.bmp"};

void sound_on_off()
{
	if (sound)
	{
		PlaySoundA("start_music.wav", NULL, SND_LOOP | SND_ASYNC);
	}
	else
	{
		PlaySound(NULL, 0, 0);
	}
}
int bx = 800;	 // boss er x axis e  initial obosthan
int by = 0;		 // boss er y axis e initial obosthan
int bw = 200;	 // boss er prostho
int bh = 200;	 // boss er doirgho
int bactive = 0; // boss active kina
void boss_enter(int score)
{
	if (score >= 100 && bactive == 0)
	{
		bactive = 1;
	}
}
int p = 0;
void boss_moving()
{
	if (bactive == 1)
	{
		if (p == 0)
		{
			by = by + 10;
			if (by >= 700)
				p = 1;
		}
		else if (p == 1)
		{
			by = by - 10;
			if (by <= 0)
				p = 0;
		}
	}
}

void loadHighScore()
{
	FILE *file = fopen("highscore.txt", "r");
	if (file)
	{
		fscanf(file, "%d", &highScore);
		fclose(file);
	}
	else
	{
		highScore = 0;
	}
}
void saveHighScore()
{
	FILE *file = fopen("highscore.txt", "w");
	if (file)
	{
		fprintf(file, "%d", highScore);
		fclose(file);
	}
}

int bullx[10];
int bully[10];
int bullactive[10];
int bullspeed = 15;
void initbullets()
{
	for (int i = 0; i < 1; i++)
	{
		bullactive[i] = 0;
	}
}
int fireballx[10], firebally[10];
int fireballactive[10];
int fireballc = 10;
int fireballs = 5;
int fireballw = 20, fireballh = 20;
void init_fire()
{
	for (int i = 0; i < 10; i++)
	{
		fireballactive[i] = 0;
	}
}
void boss_fire(int x)
{
	for (int i = 0; i < 10; i++)
	{
		if (fireballactive[i] == 0 && x > 100)
		{
			fireballx[i] = 900;
			firebally[i] = by + 50;
			fireballactive[i] = 1;
			// PlaySoundA("shoot.wav", NULL, SND_ASYNC | SND_FILENAME);
			break;
		}
	}
}

void fire_bullet()
{
	for (int i = 0; i < 100; i++)
	{
		if (bullactive[i] == 0)
		{
			bullx[i] = 213;
			bully[i] = rocketlength + 45;
			bullactive[i] = 1;
			break;
		}
	}
}
void move_fire_ball()
{
	boss_fire(score);
	for (int i = 0; i < 1; i++)
	{
		if (fireballactive[i])
		{
			fireballx[i] -= 20;
			if (fireballx[i] < 0)
			{
				fireballactive[i] = 0;
			}
		}
	}
}
void move_bullets()
{
	for (int i = 0; i < 10; i++)
	{
		if (bullactive[i])
		{
			bullx[i] += bullspeed;
			if (bullx[i] > 1000)
			{
				bullactive[i] = 0;
			}
		}
	}
}
int ox[10];
int oy[10];
int oactive[10];
int ospeed[10];
void init_obs()
{
	for (int i = 0; i < 10; i++)
	{
		ox[i] = 900 + rand() % 100;
		oy[i] = rand() % 700;
		oactive[i] = 1;
		ospeed[i] = 8 + rand() % 8;
	}
}
void move_obs()
{
	for (int i = 0; i < 10; i++)
	{
		if (oactive[i])
		{
			ox[i] -= ospeed[i];
			if (ox[i] < 0)
			{
				ox[i] = rand() % 1000 + 900;
				oy[i] = rand() % 700;
				ospeed[i] = 8 + rand() % 8;
			}
		}
		else
		{
			ox[i] = rand() % 1000 + 900;
			oy[i] = rand() % 700;
			ospeed[i] = 8 + rand() % 8;
			oactive[i] = 1;
		}
	}
}
void coll_fire_rocket()
{
	for (int i = 0; i < 10; i++)
	{
		if (fireballactive[i] == 1)
		{

			if (fireballx[i] < rocketwidth && fireballx[i] + fireballw > 213 && firebally[i] < rocketlength + 80 && firebally[i] + fireballh > rocketlength)
			{
				fireballactive[i] = 0;
				lives--;
				blink = 1;
				blink_per_ms = 50;
				if (lives == 0)
				{
					game = 6;
				}
			}
		}
	}
}

void check_collision()
{

	for (int i = 0; i < 10; i++)
	{
		if (bullactive[i] == 1)
		{
			for (int j = 0; j < 6; j++)
			{
				if (oactive[j] == 1)
				{

					if ((bullx[i] <= ox[j] + obsw) && (bullx[i] + bullw >= ox[j]) && (bully[i] <= oy[j] + obsh) && (bully[i] + bullh >= oy[j]))
					{
						coll_active = 1;
						coll_x = bullx[i];
						coll_y = bully[i];
						bullactive[i] = 0;
						oactive[j] = 0;
						score = score + 5;
						if (score % 500 == 0)
						{
							lives = (lives + 1) % 5;
						}
						if (score > highScore)
						{
							highScore = score;
						}
						saveHighScore();

						ox[j] = rand() % 100 + 900;
						oy[j] = rand() % 600;
						ospeed[j] = 8 + rand() % 8;
						oactive[j] = 1;
					}
				}
			}
		}
	}
}
void collision_moving()
{
	if (coll_active == 1)
	{
		coll_image = coll_image + 1;
		if (coll_image >= 10)
		{
			coll_active = 0;
			coll_image = 0;
		}
	}
}
void iDraw()
{
	iClear();
	if (game == 0)
	{
		iShowBMP(0, 0, "homepage.bmp");
		iShowBMP2(420, 300, "playbuttonpdn.bmp", 0);
		iShowBMP2(360, 50, "house.bmp", 0);
		iShowBMP2(460, 50, "achievement.bmp", 0);
		iShowBMP2(560, 50, "settings.bmp", 0);
		iShowBMP2(850, 600, "info.bmp", 0);
		score = 0;
	}
	else if (game == 1)
	{
		boss_enter(score);
		move_fire_ball;
		for (int i = 0; i < 100; i++)
		{
			if (10 * i > iScreenWidth)
				continue;

			iShowBMP(10 * i, 0, background[(i + background_offset) % 100]);
		}
		if (blink == 1 && blink_per_ms > 0)
		{

			if (blink_per_ms % 2 == 0)
			{
				iShowBMP2(40, rocketlength, "rocket.bmp", 0);
			}
			blink_per_ms--;
			if (blink_per_ms == 0)
			{
				blink = 0;
			}
		}
		else
		{
			iShowBMP2(40, rocketlength, "rocket.bmp", 0);
		}

		{
			for (int i = 0; i < 10; i++)
			{
				if (bullactive[i])
				{
					iShowBMP2(bullx[i], bully[i], "bullet.bmp", 0);
				}
			}
		}
		// if (paused)
		// {
		// 	iShowBMP2()

		// }
		for (int i = 0; i < 6; i++)
		{
			if (oactive[i])
			{
				iShowBMP2(ox[i], oy[i], obstacles[0], 0);
			}
		}

		// for (int i=0;i<10;i++)
		// {
		// 	iShowBMP2(coll_x,coll_y,clashImage[i],0);
		// }
		if (bactive == 1)
		{
			iShowBMP2(bx, by, "boss.bmp", 0);
		}
		for (int i = 0; i < 1; i++)
		{
			if (fireballactive[i])
			{
				iShowBMP2(fireballx[i], firebally[i], "fire.bmp", 0);
			}
		}
		if (coll_active)
		{
			iShowBMP2(coll_x, coll_y, clashImage[coll_image], 0);
		}
		iSetColor(255, 255, 255);
		char score_text[20];
		sprintf(score_text, "Score         : %d", score);
		iText(10, 670, score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		char high_score_text[30];
		sprintf(high_score_text, "High Score: %d", highScore);
		iText(10, 640, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		char live[30];
		sprintf(high_score_text, "Health: %d", lives);
		iText(880, 670, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
	}

	else if (game == 2)
	{
		// iShowBMP(0, 0, "home_2.bmp");
		iShowBMP(0, 0, "menu.bmp");
		iShowBMP2(50, 540, "left.bmp", 0);
	}
	else if (game == 3)
	{
		iShowBMP(0, 0, "home_2.bmp");
		iShowBMP2(50, 540, "left.bmp", 0);
		iSetColor(255, 255, 255);
		char high_score_text[30];
		sprintf(high_score_text, "HIGHEST SCORE        %d", highScore);
		iText(300, 600, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		sprintf(high_score_text, "PUSHPITA DEY     :        %d", highScore);
		iText(300, 550, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		sprintf(high_score_text, "SARA KANON       :        %d", 3000);
		iText(300, 510, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		sprintf(high_score_text, "NABIHA TAIYEBA   :        %d", 2000);
		iText(300, 470, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		sprintf(high_score_text, "JARIF RAHMAN     :       %d", 1500);
		iText(300, 430, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		sprintf(high_score_text, "SUBORNO VOUMIK   :        %d", 1000);
		iText(300, 390, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		sprintf(high_score_text, "KANTA BISWAS     :        %d", 500);
		iText(300, 350, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
	}
	else if (game == 4)
	{
		iShowBMP(0, 0, "home_2.bmp");
		if (sound)
		{
			iShowBMP2(400, 300, "soundon.bmp", 0);
		}
		else
		{
			iShowBMP2(400, 300, "soundoff.bmp", 0);
		}

		iShowBMP2(50, 560, "left.bmp", 0);
	}
	else if (game == 5)
	{
		iShowBMP(0, 0, "infopage.bmp");
		iShowBMP2(50, 560, "left.bmp", 0);
	}
	else if (game == 6)
	{
		// iShowBMP(0, 0, "gameover.bmp");
		iShowBMP(0, 0, "gameover.bmp");
		// iShowBMP2(50, 560, "left.bmp", 0);
		iSetColor(255, 255, 255);
		char score_text[20];
		sprintf(score_text, "%d", score);
		// iSetFont("Arial", 40,ITALIC_FONTTYPE);
		iText(570, 350, score_text, GLUT_BITMAP_TIMES_ROMAN_24);
		char high_score_text[30];
		sprintf(high_score_text, "%d", highScore);
		iText(570, 290, high_score_text, GLUT_BITMAP_TIMES_ROMAN_24);
	}
}

void rot()
{
	background_offset = (background_offset + 1);
}

void iMouseMove(int mx, int my)
{
	// printf("x = %d, y= %d\n",mx,my);
	// place your codes here
}

void iMouse(int button, int state, int mx, int my)
{
	if (game == 0)
	{
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
		{
			if ((mx >= 420 && mx <= 420 + 150) && my >= 300 && my <= (300 + 117))
			{
				game = 1;
			}
			else if ((mx >= 360 && mx <= 430) && (my >= (50)) && my <= (100))
			{
				game = 2;
			}
			else if ((mx >= 460 && mx <= 520) && my >= (80 - sqrt((30 * 30) - ((490 - mx) * (490 - mx)))) && my <= (80 + sqrt((30 * 30) - ((490 - mx) * (490 - mx)))))
			{
				game = 3;
			}
			else if ((mx >= 560 && mx <= 620) && my >= (80 - sqrt((30 * 30) - ((590 - mx) * (590 - mx)))) && my <= (80 + sqrt((30 * 30) - ((590 - mx) * (590 - mx)))))
			{
				game = 4;
			}
			else if ((mx >= 850 && mx <= 850 + 120) && (my >= 600 && my <= 600 + 53))
			{
				game = 5;
			}
		}
	}
	else if (game == 5)
	{
		if ((mx >= 40 && mx <= 40 + 120) && (my >= 560 && my <= 560 + 85))
		{
			game = 0;
		}
	}
	else if (game == 3)
	{
		if ((mx >= 40 && mx <= 40 + 120) && (my >= 560 && my <= 560 + 85))
		{
			game = 0;
		}
	}
	else if (game == 6)
	{
		if ((mx >= 270 && mx <= 270 + 461) && (my >= 10 && my <= 127 + 10))
		{
			game = 1;
			score = 0;
			lives = 5;
		}
	}
	else if (game == 2)
	{
		if ((mx >= 40 && mx <= 40 + 120) && (my >= 560 && my <= 560 + 85))
		{
			game = 0;
		}
	}
	else if (game == 4)
	{
		if ((mx >= 40 && mx <= 40 + 120) && (my >= 560 && my <= 560 + 85))
		{
			game = 0;
		}

		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
		{
			if (mx >= 400 && mx <= 500 && my >= 300 && my <= 350)
			{
				sound = !sound;
				sound_on_off();
			}
		}
		else if (game == 1)
		{
			if (lives == 0)
			{
				game = 6;
			}
		}
	}
}
int paused = 0;
void iKeyboard(unsigned char key)
{
	if (key == 'q')
	{
		exit(0);
	}
	else if (game == 1 && key == ' ')
	{
	 	fire_bullet();
	} 
	// if (game =1 && (key == 'p' || key == 'P'))
	// {
	// 	paused = 1;
	// 	iPauseTimer(0); 
	// } 
	// if (game =1 && (key == 'r' || key == 'R'))
	// {
	// 	paused = 0;
	// 	iResumeTimer(0);
	// }
}
void iSpecialKeyboard(unsigned char key)
{
	if (key == GLUT_KEY_END)
	{
		exit(0);
	}
	if (game == 1 && key == GLUT_KEY_RIGHT && rocketwidth >= 0 && rocketwidth <= 330)
	{
	}
	else if (game == 1 && key == GLUT_KEY_UP && rocketlength >= 0 && rocketlength + 30 <= 630)
	{
		rocketlength += 30;
	}
	else if (game == 1 && key == GLUT_KEY_DOWN && rocketlength - 30 >= 0 && rocketlength - 30 <= 680)
	{
		rocketlength -= 30;
	}
	else if (game == 1 && key == GLUT_KEY_LEFT && rocketwidth >= 20 && rocketwidth <= 350)
	{
	}
	// ei function e just rocket keyboard e up r down chaple upore ba niche name
}

int main()
{
	srand(time(0));
	init_obs();
	loadHighScore();
	iSetTimer(10, collision_moving);
	iSetTimer(2, move_fire_ball);
	iSetTimer(20, boss_moving);
	iSetTimer(10, coll_fire_rocket);
	iSetTimer(10, check_collision);
	iSetTimer(2, move_bullets);
	iSetTimer(12, move_obs);
	iSetTimer(1, rot);
	sound_on_off();
	// PlaySoundA("start_music.wav", NULL, SND_LOOP | SND_ASYNC);
	iInitialize(1000, 700, "space shooter");
	return 0;
}