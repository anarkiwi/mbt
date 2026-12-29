function decodeUplink(input) {
  var b = input.bytes;
  if (input.fPort !== 1 || b.length !== 4)
    return { errors: ["Expected four bytes on port 1"] };
  var mm = b[0] * 256 + b[1];
  return { data: {
    depth_mm: mm === 65535 ? null : mm,
    sensor_fault: mm === 65535,
    adc: b[2] * 256 + b[3]
  } };
}
