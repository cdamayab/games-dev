#include<stdio.h>
#include<stdlib.h>
#include<GL/glut.h>
#include<math.h>

#define PI 3.14159265359
#define PI2 PI/2
#define PI3 3*PI/2
#define DR 0.0174533 // un grado en radianes
#define showGrid 1
#define numberRays 60

float px, py; // Posocion del jugador
float pdx,pdy,pa; // Deltas y angulo
int mapX=8;
int mapY=8;
int mapS=64;
int map[]=
{
	1,1,1,1,1,1,1,1,
	1,0,1,0,0,0,0,1,
	1,0,1,0,0,0,0,1,
	1,0,1,0,0,0,0,1,
	1,0,0,0,0,0,0,1,
	1,0,2,0,0,1,0,1,
	1,0,0,0,0,0,0,1,
	1,1,1,1,1,1,1,1,
};

void drawPlayer()
{
	glColor3f(1,1,0);
	glPointSize(8);
	glBegin(GL_POINTS);
	glVertex2i(px,py);
	glEnd();
	
	glLineWidth(3);
	glBegin(GL_LINES);
	glVertex2i(px,py);
	glVertex2i(px+pdx*5,py+pdy*5);
	glEnd();
}

void drawMap2D()
{
	int x,y,x0,y0;
	for(y=0;y<mapY;y++)
	{
		for(x=0;x<mapX;x++)
		{
			if(map[y*mapX+x]==1)
			{
				glColor3f(1,1,1);
			}else{
				glColor3f(0,0,0);
			}
			x0=x*mapS;
			y0=y*mapS;
			glBegin(GL_QUADS);
			glVertex2i(x0       +showGrid,y0        +showGrid);
			glVertex2i(x0       +showGrid,y0+mapS   -showGrid);
			glVertex2i(x0+mapS  -showGrid,y0+mapS   -showGrid);
			glVertex2i(x0+mapS  -showGrid,y0        +showGrid);
			glEnd();
		}
	}
}

float dist(float ax, float ay, float bx, float by, float ang)
{
	return ( sqrt((bx-ax)*(bx-ax) + (by-ay)*(by-ay) ) );
}

void drawRays2D()
{
	int r,mx,my,mp,dof;
	float rx,ry,ra,xo,yo;
	ra=pa-DR*(numberRays/2)/*Mitad lado y lado*/; if(ra<0){ra+=2*PI;} if(ra>2*PI){ ra-=2*PI;}
	float disT;
	//ra=pa;
	for(r=0;r<numberRays;r++){
		int mv=0,mh=0;
		//Check horizontal lines
		dof=0;
		float disH=1000000,hx=px,hy=py;
		float aTan=-1/tan(ra);
		if(ra>PI){ ry=(((int)py>>6)<<6)-0.0001; rx=(py-ry)*aTan+px; yo=-64; xo=-yo*aTan;} //Up
		if(ra<PI){ ry=(((int)py>>6)<<6)+64    ; rx=(py-ry)*aTan+px; yo= 64; xo=-yo*aTan;} //Down
		//Looking straight left or right
		if(ra==0 || ra==PI){ rx=px; ry=py; dof=8;}
		while(dof<8)
		{
			mx=(int)(rx)>>6; 
			my=(int) (ry)>>6; 
			mp=my*mapX+mx;
			if(mp>0 && mp<mapX*mapY && map[mp]>0){mh=map[mp];hx=rx;hy=ry;disH=dist(px,py,hx,hy,ra);      dof = 8;} //Hit wall
			else{ rx+=xo; ry+=yo; dof+=1;} //Next line
		}
		//glColor3f(0,1,0);
		//glLineWidth(1);
		//glBegin(GL_LINES);
		//glVertex2i(px,py);
		//glVertex2i(rx,ry);
		//glEnd();
		
		//Check vertical lines
		dof=0;
		float disV=1000000,vx=px,vy=py;
		float nTan=-tan(ra);
		if(ra>PI2 || ra<PI3){ rx=(((int)px>>6)<<6)-0.0001; ry=(px-rx)*nTan+py; xo=-64; yo=-xo*nTan;} //Left
		if(ra<PI2 || ra>PI3){ rx=(((int)px>>6)<<6)+64    ; ry=(px-rx)*nTan+py; xo= 64; yo=-xo*nTan;} //right
		//Looking straight up or down
		if(ra==0 || ra==PI){ rx=px; ry=py; dof=8;}
		while(dof<8)
		{
			mx=(int)(rx)>>6; 
			my=(int) (ry)>>6; 
			mp=my*mapX+mx;
			if(mp>0 && mp<mapX*mapY && map[mp]>0){mv=map[mp];vx=rx;vy=ry;disV=dist(px,py,vx,vy,ra);      dof = 8;} //Hit wall
			else{ rx+=xo; ry+=yo; dof+=1;} //Next line
		}
		
		if(disV<disH){ rx=vx; ry=vy; disT=disV; glColor3f(0.9,0,0);}    //vertical wall
		if(disH<disV){ rx=hx; ry=hy; disT=disH; glColor3f(0.7,0,0);}    //horizontal wall
		//glColor3f(1,0,0);
		glLineWidth(1);
		glBegin(GL_LINES);
		glVertex2i(px,py);
		glVertex2i(rx,ry);
		glEnd();
		
		//Draw 3d walls
		float ca=pa-ra; if(ca<0){ca+=2*PI;} if(ca>2*PI){ ca-=2*PI;} disT=disT*cos(ca); //Correct fisheye effect
		float lineH=(mapS*320)/disT; if(lineH>320){lineH=320;}	//line heigth
		float lineO=160-lineH/2;								//line offset
		//color wall
		if(mv==2){ glColor3f(0,0,0.7);}
		if(mh==2){ glColor3f(0,0,0.4);}
		glLineWidth(8);
		glBegin(GL_LINES);
		glVertex2i(r*8+530,lineO);
		glVertex2i(r*8+530,lineH+lineO);
		glEnd();
		
		ra+=DR; if(ra<0){ra+=2*PI;} if(ra>2*PI){ ra-=2*PI;}
	}
}

void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	drawMap2D();
	drawRays2D();
	drawPlayer();
	glutSwapBuffers();
}

void buttons(unsigned char key, int x, int y)
{
	//if(key=='a'){px-=5;}
	//if(key=='d'){px+=5;}
	//if(key=='w'){py-=5;}
	//if(key=='s'){py+=5;}
	if(key=='a'){pa-=0.1; if(pa<   0){ pa+=2*PI; } pdx=cos(pa)*5; pdy=sin(pa)*5; }
	if(key=='d'){pa+=0.1; if(pa>2*PI){ pa-=2*PI; } pdx=cos(pa)*5; pdy=sin(pa)*5; }
	if(key=='w'){px+=pdx; py+=pdy;}
	if(key=='s'){px-=pdx; py-=pdy;}
	glutPostRedisplay();
}

void init()
{
	glClearColor(0.3,0.3,0.3,0);
	gluOrtho2D(0,1024,512,0);
	px = 300;
	py=300;
	pdx=cos(pa)*5;
	pdy=sin(pa)*5;
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowSize(1024, 512);
	glutCreateWindow("Raycaster-test");
	init();
	glutDisplayFunc(display);
	glutKeyboardFunc(buttons);
	glutMainLoop();
} 