#pragma once

// ============================================================
//  motion.h — Full Gait Sequences (18 Servos)
//  Restored from original Arduino R4 baseline
// ============================================================

#include "servo_control.h"

// Helper to update servo state from original indices
// Index Mapping:
// 1->0, 2->1, 3->2 | 5->3, 6->4, 7->5 | 13->6, 14->7, 15->8
// 17->9, 18->10, 19->11 | 25->12, 26->13, 27->14 | 29->15, 30->16, 31->17

void Move_FWD() {
  // Step 1
  SMov[15]=SAdj[15]+1490; SMov[16]=SAdj[16]+790;  SMov[17]=SAdj[17]+1990;
  SMov[9] =SAdj[9]+1625;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1480;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1830;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1415; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 2
  SMov[15]=SAdj[15]+1690; SMov[16]=SAdj[16]+790;  SMov[17]=SAdj[17]+1990;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1225;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1555;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+2090;  SMov[8] =SAdj[8]+990;
  SMov[12]=SAdj[12]+1490; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 3
  SMov[15]=SAdj[15]+1890; SMov[16]=SAdj[16]+1150; SMov[17]=SAdj[17]+1440;
  SMov[9] =SAdj[9]+1475;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1150;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+2090;  SMov[8] =SAdj[8]+990;
  SMov[12]=SAdj[12]+1565; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1490;
  Send_Comm();

  // Step 4
  SMov[29-15+15-15] = SAdj[15]+1815; // I'll use direct indices now to avoid confusion
  SMov[15]=SAdj[15]+1815; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1700;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1380;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1640; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 5
  SMov[15]=SAdj[15]+1740; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1325;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1455;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1590; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 6
  SMov[15]=SAdj[15]+1665; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1250;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1600;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1855;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1390; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 7
  SMov[15]=SAdj[15]+1590; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1525;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1930;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1605;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1190; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 8
  SMov[15]=SAdj[15]+1515; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1265; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1490;
  Send_Comm();

  // Step 9
  SMov[15]=SAdj[15]+1440; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1700;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1380;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1755;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1340; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();
}

void Move_BWD() {
  // Step 1
  SMov[15]=SAdj[15]+1440; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1700;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1380;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1755;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1340; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 2
  SMov[15]=SAdj[15]+1515; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1265; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1490;
  Send_Comm();

  // Step 3
  SMov[15]=SAdj[15]+1590; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1525;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1930;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1605;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1190; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 4
  SMov[15]=SAdj[15]+1665; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1250;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1600;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1855;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1390; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 5
  SMov[15]=SAdj[15]+1740; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1325;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1455;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1590; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 6
  SMov[15]=SAdj[15]+1815; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1855;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1390; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 7
  SMov[15]=SAdj[15]+1890; SMov[16]=SAdj[16]+1150; SMov[17]=SAdj[17]+1440;
  SMov[9] =SAdj[9]+1475;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1150;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1565; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1490;
  Send_Comm();

  // Step 8
  SMov[15]=SAdj[15]+1690; SMov[16]=SAdj[16]+1225; SMov[17]=SAdj[17]+1440;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1225;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1555;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1490; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 9
  SMov[15]=SAdj[15]+1490; SMov[16]=SAdj[16]+1300; SMov[17]=SAdj[17]+1440;
  SMov[9] =SAdj[9]+1625;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1480;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1830;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1415; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();
}

void Move_LFT() {
  // Step 1
  SMov[15]=SAdj[15]+1490; SMov[16]=SAdj[16]+790;  SMov[17]=SAdj[17]+1990;
  SMov[9] =SAdj[9]+1625;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1755;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1340; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 2
  SMov[15]=SAdj[15]+1690; SMov[16]=SAdj[16]+790;  SMov[17]=SAdj[17]+1990;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1225;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1265; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 3
  SMov[15]=SAdj[15]+1890; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1475;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1150;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1930;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1605;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1190; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 4
  SMov[15]=SAdj[15]+1815; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1855;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1390; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 5
  SMov[15]=SAdj[15]+1740; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1325;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1455;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1590; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 6
  SMov[15]=SAdj[15]+1665; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1250;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1600;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1700;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1380;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1640; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 7
  SMov[15]=SAdj[15]+1590; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1525;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+2090;  SMov[8] =SAdj[8]+990;
  SMov[12]=SAdj[12]+1565; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 8
  SMov[15]=SAdj[15]+1515; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1555;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+2090;  SMov[8] =SAdj[8]+990;
  SMov[12]=SAdj[12]+1490; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1490;
  Send_Comm();

  // Step 9
  SMov[15]=SAdj[15]+1440; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1700;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1380;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1480;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1830;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1415; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();
}

void Move_RGT() {
  // Step 1
  SMov[15]=SAdj[15]+1440; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1700;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1380;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1480;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1830;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1415; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 2
  SMov[15]=SAdj[15]+1515; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1555;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+2090;  SMov[8] =SAdj[8]+990;
  SMov[12]=SAdj[12]+1490; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1490;
  Send_Comm();

  // Step 3
  SMov[15]=SAdj[15]+1590; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+790;   SMov[11]=SAdj[11]+1890;
  SMov[0] =SAdj[0]+1525;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+2090;  SMov[8] =SAdj[8]+990;
  SMov[12]=SAdj[12]+1565; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 4
  SMov[15]=SAdj[15]+1665; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1250;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1600;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1700;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1380;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1640; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 5
  SMov[15]=SAdj[15]+1740; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1325;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1450;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1455;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1590; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 6
  SMov[15]=SAdj[15]+1815; SMov[16]=SAdj[16]+1440; SMov[17]=SAdj[17]+1490;
  SMov[9] =SAdj[9]+1400;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+790;   SMov[2] =SAdj[2]+1890;
  SMov[3] =SAdj[3]+1855;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1530;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1390; SMov[13]=SAdj[13]+2090; SMov[14]=SAdj[14]+890;
  Send_Comm();

  // Step 7
  SMov[15]=SAdj[15]+1890; SMov[16]=SAdj[16]+1150; SMov[17]=SAdj[17]+1440;
  SMov[9] =SAdj[9]+1475;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1150;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1930;  SMov[4] =SAdj[4]+1440;  SMov[5] =SAdj[5]+1440;
  SMov[6] =SAdj[6]+1605;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1190; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 8
  SMov[15]=SAdj[15]+1690; SMov[16]=SAdj[16]+1225; SMov[17]=SAdj[17]+1440;
  SMov[9] =SAdj[9]+1550;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1225;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1780;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1680;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1265; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();

  // Step 9
  SMov[15]=SAdj[15]+1490; SMov[16]=SAdj[16]+1300; SMov[17]=SAdj[17]+1440;
  SMov[9] =SAdj[9]+1625;  SMov[10]=SAdj[10]+1440; SMov[11]=SAdj[11]+1440;
  SMov[0] =SAdj[0]+1300;  SMov[1] =SAdj[1]+1440;  SMov[2] =SAdj[2]+1440;
  SMov[3] =SAdj[3]+1630;  SMov[4] =SAdj[4]+2090;  SMov[5] =SAdj[5]+990;
  SMov[6] =SAdj[6]+1755;  SMov[7] =SAdj[7]+1440;  SMov[8] =SAdj[8]+1440;
  SMov[12]=SAdj[12]+1340; SMov[13]=SAdj[13]+1440; SMov[14]=SAdj[14]+1390;
  Send_Comm();
}

void Move_SHK() {
  SMov[3] = SAdj[3] + 1117; SMov[4] = SAdj[4] + 2218; SMov[5] = SAdj[5] + 1828; Send_Comm();
  SMov[5] = SAdj[5] + 1246; Send_Comm();
  SMov[5] = SAdj[5] + 1795; Send_Comm();
  SMov[5] = SAdj[5] + 1182; Send_Comm();
  SMov[5] = SAdj[5] + 1763; Send_Comm();
  SMov[5] = SAdj[5] + 1117; Send_Comm();
  SMov[3]=SAdj[3]+1440; SMov[4]=SAdj[4]+1440; SMov[5]=SAdj[5]+1440; Send_Comm();
}

void Move_WAV() {
  SMov[3] = SAdj[3] + 1058; SMov[4] = SAdj[4] + 1975; SMov[5] = SAdj[5] + 2280; Send_Comm();
  SMov[3] = SAdj[3] + 1478; Send_Comm();
  SMov[3] = SAdj[3] + 1096; Send_Comm();
  SMov[3] = SAdj[3] + 1478; Send_Comm();
  SMov[3] = SAdj[3] + 1096; Send_Comm();
  SMov[3] = SAdj[3] + 1478; Send_Comm();
  SMov[3]=SAdj[3]+1440; SMov[4]=SAdj[4]+1440; SMov[5]=SAdj[5]+1440; Send_Comm();
}

void Adj_LF() {
  SAdj[4]+=50; SAdj[5]-=25; SAdj[13]+=50; SAdj[14]-=25; SAdj[7]+=50; SAdj[8]-=25;
  SAdj[1]+=50; SAdj[2]-=25; SAdj[10]+=50; SAdj[11]-=25; SAdj[16]+=50; SAdj[17]-=25;
  Pos_SRV();
}
void Adj_RG() {
  SAdj[4]-=50; SAdj[5]+=25; SAdj[13]-=50; SAdj[14]+=25; SAdj[7]-=50; SAdj[8]+=25;
  SAdj[1]-=50; SAdj[2]+=25; SAdj[10]-=50; SAdj[11]+=25; SAdj[16]-=50; SAdj[17]+=25;
  Pos_SRV();
}
void Adj_HU() {
  SAdj[4]-=50; SAdj[5]+=25; SAdj[13]+=50; SAdj[14]-=25; SAdj[1]+=50; SAdj[2]-=25; SAdj[16]-=50; SAdj[17]+=25;
  Pos_SRV();
}
void Adj_HD() {
  SAdj[4]+=50; SAdj[5]-=25; SAdj[13]-=50; SAdj[14]+=25; SAdj[1]-=50; SAdj[2]+=25; SAdj[16]+=50; SAdj[17]-=25;
  Pos_SRV();
}
void Adj_HG() {
  SAdj[4]-=50; SAdj[5]+=25; SAdj[13]-=50; SAdj[14]+=25; SAdj[7]-=50; SAdj[8]+=25;
  SAdj[1]+=50; SAdj[2]-=25; SAdj[10]+=50; SAdj[11]-=25; SAdj[16]+=50; SAdj[17]-=25;
  Pos_SRV();
}
void Adj_LW() {
  SAdj[4]+=50; SAdj[5]-=25; SAdj[13]+=50; SAdj[14]-=25; SAdj[7]+=50; SAdj[8]-=25;
  SAdj[1]-=50; SAdj[2]+=25; SAdj[10]-=50; SAdj[11]+=25; SAdj[16]-=50; SAdj[17]+=25;
  Pos_SRV();
}
void Adj_TL() {
  SAdj[3]-=50; SAdj[6]-=50; SAdj[12]-=50; SAdj[0]-=50; SAdj[9]-=50; SAdj[15]-=50;
  Pos_SRV();
}
void Adj_TR() {
  SAdj[3]+=50; SAdj[6]+=50; SAdj[12]+=50; SAdj[0]+=50; SAdj[9]+=50; SAdj[15]+=50;
  Pos_SRV();
}
