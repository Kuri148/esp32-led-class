side=10;
halfSide= side/2;

rectangleLength=side*10;
rectangleHalfLength = rectangleLength/2;
rectangleQuarterLength = rectangleLength/4;

rectangleHeight=side;
rectanlgeHalfHeight=side/2;
rectangleQuarterHeight=side/4;

slotwidth = .4;
slotheight = .5;
smidge =.01;

frameWidth = 1;

module window()
{
    polygon(points=
    [[halfSide - frameWidth, halfSide- frameWidth],
    [-(halfSide- frameWidth), halfSide- frameWidth],
    [-(halfSide- frameWidth), -(halfSide- frameWidth)],
    [halfSide- frameWidth, -(halfSide- frameWidth)]]);
}

module slot()
{
    polygon(points=
    [[slotwidth, slotheight],
    [-slotwidth, slotheight],
    [-slotwidth, -slotheight],
    [slotwidth, -slotheight]]);
}

module wireSlot(shrinkFactor)
{
    polygon(points=
    [[slotwidth/shrinkFactor, slotheight/shrinkFactor],
    [-slotwidth/shrinkFactor, slotheight/shrinkFactor],
    [-slotwidth/shrinkFactor, -slotheight/shrinkFactor],
    [slotwidth/shrinkFactor, -slotheight/shrinkFactor]]);
}

//slot();

module backboard()
{
        polygon(points=
    [[rectangleQuarterLength,rectanlgeHalfHeight],
    [-(rectangleQuarterLength+1), rectanlgeHalfHeight],
    [-(rectangleQuarterLength+1), -rectanlgeHalfHeight],
    [rectangleQuarterLength, -rectanlgeHalfHeight]]);
}

module footboard()
{
        polygon(points=
    [[rectangleQuarterLength,rectangleQuarterHeight],
    [-(rectangleQuarterLength+1), rectangleQuarterHeight],
    [-(rectangleQuarterLength+1), -rectangleQuarterHeight],
    [rectangleQuarterLength, -rectangleQuarterHeight]]);
}

//backboard();

module slottedBackboard()
{
    difference()
    {
        backboard();
        for (i= [-2:3])
        {
            translate([(i*side)-halfSide,0,0])slot();
        }
    }
}
//slottedBackboard();

module quarterDividerWall()
{
    polygon(points=
        [[0, rectanlgeHalfHeight+ slotwidth],
        [slotheight-smidge, rectanlgeHalfHeight + slotwidth],
        [slotheight-smidge, rectanlgeHalfHeight],
        [rectangleQuarterHeight, rectanlgeHalfHeight],
        [rectangleQuarterHeight, slotheight - smidge],
        [rectangleQuarterHeight + slotwidth + smidge*3, slotheight - smidge],
        [rectangleQuarterHeight + slotwidth + smidge*3, 0],
        [0,0]
        ]);
}


module halfDividerWall()
{
    quarterDividerWall();
    mirror([0,1,0])quarterDividerWall();
}

module fullDividerWall()
{
    halfDividerWall();
    mirror([1,0,0])halfDividerWall();
}

module fullDividerWallWithHole()
{
    difference()
    {
    difference()
    {
        fullDividerWall();
        translate([-2.25,0,0])scale(.91)wireSlot(2);
    }
    }
}
//slottedBackboard();
//translate([-8,0,0])color("red")fullDividerWall();

module slottedFootboard()
{
    difference()
    {
        footboard();
        for (i= [-2:3])
        {
            translate([i*side-halfSide,0,0])slot();
        }
    }
}

module frontFrame()
{
    difference()
    {
        backboard();
        for (i= [-2:3])
        {
            translate([i*side,0,0])window();
            translate([i*side-halfSide,0,0])slot();

            

        }
    }
}

module diffuserCut()
{
    difference()
    {
        backboard();
        for (i= [-2:3])
        {
            translate([i*side-halfSide,0,0])slot();
        }
    }
        
}

color("pink")translate([25, -30,0])rotate(180)frontFrame();
color("pink")translate([-25, -30,0])frontFrame();


for (i= [-5:5])
{
    translate([i*side,0,0])fullDividerWallWithHole();
}
fullDividerWallWithHole();

translate([25,-10,0])rotate(180)color("red")slottedFootboard();
translate([-25,-10,0])color("red")slottedFootboard();
translate([25,-20,0])rotate(180)color("red")slottedFootboard();
translate([-25,-20,0])color("red")slottedFootboard();

translate([-25,15,0])rotate(0)color("green")slottedBackboard();
translate([25,15,0])rotate(180)color("green")slottedBackboard();

translate([-26,30,0])rotate(0)color("orange")slottedBackboard();

translate([26,30,0])rotate(180)color("orange")slottedBackboard();
