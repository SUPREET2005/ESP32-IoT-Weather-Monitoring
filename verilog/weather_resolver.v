
module weather_resolver (
    input [1:0] humidity_status,
    input [1:0] rainfall_status,
    input [1:0] air_quality_status,
    input [1:0] temperature_status,

    output reg [1:0] active_sensor_id,
    output reg [1:0] highest_severity,
    output reg alert_trigger
);

    localparam CRITICAL = 2'b10,
               WARNING  = 2'b01,
               NORMAL   = 2'b00;

    always @(*) begin

        active_sensor_id = 2'b00;
        highest_severity = NORMAL;
        alert_trigger    = 1'b0;

        if (temperature_status == CRITICAL) begin
            active_sensor_id = 2'd3; highest_severity = CRITICAL; alert_trigger = 1'b1;
        end else if (air_quality_status == CRITICAL) begin
            active_sensor_id = 2'd2; highest_severity = CRITICAL; alert_trigger = 1'b1;
        end else if (rainfall_status == CRITICAL) begin
            active_sensor_id = 2'd1; highest_severity = CRITICAL; alert_trigger = 1'b1;
        end else if (humidity_status == CRITICAL) begin
            active_sensor_id = 2'd0; highest_severity = CRITICAL; alert_trigger = 1'b1;
        end

        else if (temperature_status == WARNING) begin
            active_sensor_id = 2'd3; highest_severity = WARNING; alert_trigger = 1'b1;
        end else if (air_quality_status == WARNING) begin
            active_sensor_id = 2'd2; highest_severity = WARNING; alert_trigger = 1'b1;
        end else if (rainfall_status == WARNING) begin
            active_sensor_id = 2'd1; highest_severity = WARNING; alert_trigger = 1'b1;
        end else if (humidity_status == WARNING) begin
            active_sensor_id = 2'd0; highest_severity = WARNING; alert_trigger = 1'b1;
        end
    end
endmodule
