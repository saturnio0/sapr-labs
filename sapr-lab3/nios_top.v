module nios_top (
    input         CLOCK_50,
    input  [3:0]  KEY,
    input  [7:0]  SW,
    output [7:0]  LEDG,
    output [17:0] LEDR
);
    wire [7:0] leds;

    nios_system u0 (
        .clk_clk         (CLOCK_50),
        .reset_reset_n   (KEY[0]),
        .switches_export (SW),
        .leds_export     (leds)
    );

    // бит 0: А зелёный, бит 1: А красный, бит 2: Б зелёный, бит 3: Б красный
    assign LEDG[3:0]  = {4{leds[0]}};
    assign LEDR[8:0]  = {9{leds[1]}};
    assign LEDG[7:4]  = {4{leds[2]}};
    assign LEDR[17:9] = {9{leds[3]}};
endmodule