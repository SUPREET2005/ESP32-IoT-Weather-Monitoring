
`timescale 1ns/1ps

module weather_resolver_tb;

    reg [1:0] humidity;
    reg [1:0] rainfall;
    reg [1:0] air_quality;
    reg [1:0] temperature;

    wire [1:0] active_id;
    wire [1:0] max_sev;
    wire alert;

    weather_resolver uut (
        .humidity_status(humidity),
        .rainfall_status(rainfall),
        .air_quality_status(air_quality),
        .temperature_status(temperature),
        .active_sensor_id(active_id),
        .highest_severity(max_sev),
        .alert_trigger(alert)
    );

    initial begin

        $dumpfile("simulation.vcd");
        $dumpvars(0, weather_resolver_tb);

        // Scenario 1: All sensors normal
        humidity = 2'b00;
        rainfall = 2'b00;
        air_quality = 2'b00;
        temperature = 2'b00;
        #10;

        // Scenario 2: Rainfall warning
        rainfall = 2'b01;
        #10;

        // Scenario 3: Temperature warning
        temperature = 2'b01;
        #10;

        // Scenario 4: Humidity critical
        humidity = 2'b10;
        #10;

        // Scenario 5: Air quality critical
        air_quality = 2'b10;
        #10;

        // Scenario 6: All sensors normal
        humidity = 2'b00;
        rainfall = 2'b00;
        air_quality = 2'b00;
        temperature = 2'b00;
        #10;

        $display("Simulation complete.");
        $finish;

    end

endmodule
