import processing.serial.*;

Serial myPort;
String data = "";

int angle = 0;
int distance = 0;

void setup() {
  size(1000, 600);
  myPort = new Serial(this, "COM5", 9600); // COM3 ko apne Arduino ke COM port se replace karo
  myPort.bufferUntil('\n');
}

void draw() {
  background(0);

  translate(width/2, height-20);

  stroke(0,255,0);
  noFill();

  // Radar circles
  arc(0,0,800,800,PI,TWO_PI);
  arc(0,0,600,600,PI,TWO_PI);
  arc(0,0,400,400,PI,TWO_PI);
  arc(0,0,200,200,PI,TWO_PI);

  // Scan line
  strokeWeight(2);
  line(0,0,
       400*cos(radians(angle-180)),
       400*sin(radians(angle-180)));

  // Object point
  if(distance < 200){
    fill(255,0,0);
    noStroke();
    ellipse(distance*2*cos(radians(angle-180)),
            distance*2*sin(radians(angle-180)),
            10,10);
  }

  fill(0,255,0);
  textSize(20);
  text("Angle : "+angle, -450,-20);
  text("Distance : "+distance+" cm", 200,-20);
}

void serialEvent(Serial myPort){
  data = trim(myPort.readStringUntil('\n'));

  if(data != null){
    String[] values = split(data, ',');

    if(values.length==2){
      angle = int(values[0]);
      distance = int(values[1]);
    }
  }
}