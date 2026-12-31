module vga_tb #(
    parameter PIXEL_CLK_FREQ = 25_200_000,
    //prescaled image size
    parameter IMAGE_WIDTH = 320,
    parameter IMAGE_HEIGHT = 240,
    parameter I_LIMIT = 64,
    //Blanking parameters for 640 x 480
    parameter FRONT_PORCH_X = 16,
    parameter SYNC_PULSE_X = 96,
    parameter BACK_PORCH_X = 48,
    parameter FRONT_PORCH_Y = 10,
    parameter SYNC_PULSE_Y = 2,
    parameter BACK_PORCH_Y = 33
);
    // timeunit 1ns;
    // timeprecision 1ps;

    //control inputs
    logic rst;
    logic clk = 0;

    always #(1s / (2.0 * PIXEL_CLK_FREQ)) clk = ~clk;

    //module inputs
    logic frame_ready = 0;
    logic  [$clog2(I_LIMIT+1)-1:0] screen [IMAGE_WIDTH-1:0][IMAGE_HEIGHT-1:0];

    //module outputs
    logic [3:0] vga_r;
    logic [3:0] vga_g;
    logic [3:0] vga_b;

    logic hsync;
    logic vsync;

    vga #(
        .PIXEL_CLK_FREQ(PIXEL_CLK_FREQ),
        .IMAGE_WIDTH(IMAGE_WIDTH),
        .IMAGE_HEIGHT(IMAGE_HEIGHT),
        .I_LIMIT(I_LIMIT),
        .FRONT_PORCH_X(FRONT_PORCH_X),
        .SYNC_PULSE_X(SYNC_PULSE_X),
        .BACK_PORCH_X(BACK_PORCH_X),
        .FRONT_PORCH_Y(FRONT_PORCH_Y),
        .SYNC_PULSE_Y(SYNC_PULSE_Y),
        .BACK_PORCH_Y(BACK_PORCH_Y)
    ) vga_inst (
        .clk(clk),
        .rst(rst),
        .frame_ready(frame_ready),
        .screen(screen),
        .vga_r(vga_r),
        .vga_g(vga_g),
        .vga_b(vga_b),
        .hsync(hsync),
        .vsync(vsync)
    );

    task automatic check_sync_timing();

    endtask

    initial begin
        @(negedge clk);
        rst = 1;

        @(negedge clk)
        rst = 0;

        //do something
        $finish;
    end
endmodule