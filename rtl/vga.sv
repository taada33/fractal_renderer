module vga #(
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
) (
    input logic clk,
    input logic rst,


    input logic frame_ready,
    input logic  [$clog2(I_LIMIT+1)-1:0] screen [IMAGE_WIDTH-1:0][IMAGE_HEIGHT-1:0],

    output logic [3:0] vga_r,
    output logic [3:0] vga_g,
    output logic [3:0] vga_b,

    output logic hsync,
    output logic vsync
);

    logic [$clog2(2*IMAGE_WIDTH + FRONT_PORCH_X + SYNC_PULSE_X + BACK_PORCH_X)-1:0] counter_x;
    logic [$clog2(2*IMAGE_HEIGHT + FRONT_PORCH_Y + SYNC_PULSE_Y + BACK_PORCH_Y)-1:0] counter_y;

    logic drawing;

    always_ff @(posedge clk) begin
        if(rst) begin
            vga_r <= '0;
            vga_g <= '0;
            vga_b <= '0;
            drawing <= 1'b0;
        end else if(counter_x == '0 && counter_y == '0 && frame_ready) begin
            drawing <= 1'b1;
            //draw pixel (0,0)
            case(screen[counter_x[$clog2(IMAGE_WIDTH):1]][counter_y[$clog2(IMAGE_HEIGHT):1]]) inside
                [1:3]: begin vga_r <= 0; vga_g <= 1; vga_b <= 6; end //Deep blue
                [4:7]: begin vga_r <= 1; vga_g <= 4; vga_b <= 13; end //Blue
                [8:15]: begin vga_r <= 2; vga_g <= 13; vga_b <= 15; end //Cyan
                [16:31]: begin vga_r <= 0; vga_g <= 10; vga_b <= 8; end //Teal
                [32:47]: begin vga_r <= 15; vga_g <= 10; vga_b <= 2; end //Gold
                [48:63]: begin vga_r <= 15; vga_g <= 15; vga_b <= 9; end //Pale Yellow
                64: begin vga_r <= 0; vga_g <= 0; vga_b <= 0; end //Black
                default: begin vga_r <= 0; vga_g <= 0; vga_b <= 0; end //Black
            endcase
        end else if(drawing) begin
            //check if blanking, set rgb to black.
            if(counter_x >= 2*IMAGE_WIDTH || counter_y >= 2*IMAGE_HEIGHT) begin
                vga_r <= 0;
                vga_g <= 0;
                vga_b <= 0;
            end else begin
                //draw each pixel
                case(screen[counter_x[$clog2(IMAGE_WIDTH):1]][counter_y[$clog2(IMAGE_HEIGHT):1]]) inside
                    [1:3]: begin vga_r <= 0; vga_g <= 1; vga_b <= 6; end //Deep blue
                    [4:7]: begin vga_r <= 1; vga_g <= 4; vga_b <= 13; end //Blue
                    [8:15]: begin vga_r <= 2; vga_g <= 13; vga_b <= 15; end //Cyan
                    [16:31]: begin vga_r <= 0; vga_g <= 10; vga_b <= 8; end //Teal
                    [32:47]: begin vga_r <= 15; vga_g <= 10; vga_b <= 2; end //Gold
                    [48:63]: begin vga_r <= 15; vga_g <= 15; vga_b <= 9; end //Pale Yellow
                    64: begin vga_r <= 0; vga_g <= 0; vga_b <= 0; end //Black
                    default: begin vga_r <= 0; vga_g <= 0; vga_b <= 0; end //Black
                endcase
            end
            //check if last pixel, set drawing to 1'b0.
            if((counter_x == 2*IMAGE_WIDTH + FRONT_PORCH_X + SYNC_PULSE_X + BACK_PORCH_X - 1) && (counter_y == 2*IMAGE_HEIGHT + FRONT_PORCH_Y + SYNC_PULSE_Y + BACK_PORCH_Y - 1)) begin
                drawing <= 1'b0;
            end
        end
    end


    always_ff @(posedge clk) begin
        if(rst) begin
            counter_x <= '0;
            counter_y <= '0;
        end else begin
            if(counter_x == 2*IMAGE_WIDTH + FRONT_PORCH_X + SYNC_PULSE_X + BACK_PORCH_X - 1) begin
                counter_x <= '0;
                if(counter_y == 2*IMAGE_HEIGHT + FRONT_PORCH_Y + SYNC_PULSE_Y + BACK_PORCH_Y - 1) begin
                    counter_y <= '0;
                end else begin
                    counter_y <= counter_y + 1;
                end
            end else begin
                counter_x <= counter_x + 1;
            end
        end

    end

    assign hsync = rst || !(counter_x >= 2*IMAGE_WIDTH + FRONT_PORCH_X && counter_x < 2*IMAGE_WIDTH + FRONT_PORCH_X + SYNC_PULSE_X);
    assign vsync = rst || !(counter_y >= 2*IMAGE_HEIGHT + FRONT_PORCH_Y && counter_y < 2*IMAGE_HEIGHT + FRONT_PORCH_Y + SYNC_PULSE_Y);
endmodule