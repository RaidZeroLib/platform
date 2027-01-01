use chronon_formats::collectors::binary_format::*;
use chronon_model::{NativeThreadId, ThreadStatus};
fn main() {
    let mut w = ProfileWriter::create("brain.bin", WriteOptions::default()).unwrap();
    w.set_sample_interval(std::num::NonZeroU64::new(1000));
    w.set_thread_name(1, 1, "path benchmark");
    let mut us = 0;
    for line in std::io::stdin().lines() {
        let line = line.unwrap();
        let v: Vec<_> = line.split('\t').collect();
        let f = w
            .intern_native_frame_with_position(
                v[0],
                v[1],
                ProfileFramePosition::line_only(v[2].parse().unwrap()),
            )
            .unwrap();
        for _ in 0..v[3].parse::<usize>().unwrap() {
            us += 1000;
            w.write_sample_raw(
                NativeThreadId::try_from(1u64).unwrap(),
                ProfileProcessId::try_from(1i32).unwrap(),
                us,
                ThreadStatus::ON_CPU,
                &[f],
            )
            .unwrap();
        }
    }
    w.finish().unwrap();
}
