module mandelbrot_tb #(
    parameter int M = 4,
    parameter int N = 30,
    parameter bit COMBINATIONAL = 1,
    parameter int IMAGE_WIDTH = 512,
    parameter int IMAGE_HEIGHT = 384,
    parameter int I_LIMIT = 64
);

    import "DPI-C" function int python_pixel(
        input int px,
        input int py,
        input int width,
        input int height,
        input int M,
        input int N,
        input int i_limit,
        output longint signed x[],
        output longint signed y[]
    );
    
    logic clk = 1'b0;
    logic rst;

    logic [$clog2(IMAGE_WIDTH)-1:0] px;
    logic [$clog2(IMAGE_HEIGHT)-1:0] py;

    logic escape_detect;

    always #5 clk = ~clk;

    mandelbrot # (
    .M(M),
    .N(N),
    .COMBINATIONAL(COMBINATIONAL),
    .IMAGE_WIDTH(IMAGE_WIDTH),
    .IMAGE_HEIGHT(IMAGE_HEIGHT)
    ) mandelbrot_inst (
        .clk(clk),
        .rst(rst),
        .px(px),
        .py(py),
        .escape_detect(escape_detect)
    );

    task automatic check_value(input string name,input longint signed inst_value, input longint signed test_value);
        assert(inst_value === test_value)
            // $display("%s calculated correctly as: %d", name, inst_value);
            else
            $fatal( 1, "INCORRECT. %s_inst = %d; %s =%d", name, inst_value, name, test_value);       
    endtask

    task automatic pixel_test(input [$clog2(IMAGE_WIDTH)-1:0] px_test, input [$clog2(IMAGE_HEIGHT)-1:0] py_test);
        logic [31:0] counter;
        
        longint signed expected_x[0:I_LIMIT];
        longint signed expected_y[0:I_LIMIT];
        
        int expected_iterations;
        expected_iterations = python_pixel(px_test, py_test, IMAGE_WIDTH, IMAGE_HEIGHT, M, N, I_LIMIT, expected_x, expected_y);

        if(expected_iterations == -1) begin
            $fatal(1, "C DPI failed.");
        end else begin
            //do pixel test
            //setup
            px = px_test;
            py = py_test;
            rst = 1; @(negedge clk); rst = 0;
            counter = 0;

            // $display("ITERATION %d", counter);
            check_value("x",mandelbrot_inst.x, expected_x[counter]);
            check_value("y",mandelbrot_inst.y, expected_y[counter]);

            while(escape_detect == 1'b0 && counter < expected_iterations) begin
                @(negedge clk);
                counter++;
                // $display("ITERATION %d", counter);
                check_value("x",mandelbrot_inst.x, expected_x[counter]);
                check_value("y",mandelbrot_inst.y, expected_y[counter]);
            end

            if(counter != expected_iterations) begin
                $fatal( 1, "Pixel (%d, %d) Iterations mismatch between predicted and RTL.", px_test, py_test);
            end

            if(escape_detect == 1'b0 && expected_iterations < I_LIMIT) begin
                $fatal(1, "Pixel (%d, %d) RTL did not escape as predicted.", px_test, py_test);
            end

            if(counter == I_LIMIT && escape_detect == 1'b0) begin
                // $display("Pixel reached maximum iteration limit.");
            end else begin
                // $display("Pixel (%d, %d) escapes after %d iterations", px_test, py_test, counter);
            end
        end        
    endtask


    initial begin
        for(int i = 0; i <IMAGE_WIDTH; i++) begin
            for(int j = 0; j < IMAGE_HEIGHT; j++) begin
                pixel_test(i,j);
            end
        end
        $finish;
    end


endmodule