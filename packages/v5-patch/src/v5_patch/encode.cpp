#include <pybind11/pybind11.h>

#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "relocation.h"

namespace py = pybind11;

struct Block {
    uint32_t offset, match, literal;
};
static_assert(sizeof(Block) == 12);

static std::string encode(std::string_view source, std::string_view image,
                          std::string_view records, unsigned mode) {
    if (mode > 7 || records.size() % sizeof(Block) || source.size() > 0x400000 || image.size() > 0x400000) {
        throw std::invalid_argument("invalid encoder input");
    }

    std::vector<Block> blocks(records.size() / sizeof(Block));
    if (!blocks.empty()) {
        std::memcpy(blocks.data(), records.data(), records.size());
    }

    // Validate the match ranges before giving them to the shared ARM predictor.
    std::vector<int> shifts(shift_page_count(source.size()));
    size_t pos = 0;

    for (auto [offset, match, literal] : blocks) {
        if (offset > source.size() || match > source.size() - offset ||
            match > image.size() - pos || literal > image.size() - pos - match || (!match && !literal)) {
            throw std::invalid_argument("invalid match range");
        }
        if (mode) {
            record_relocation(shifts.data(), offset, match, int(pos) - int(offset));
        }
        pos += match + literal;
    }

    if (pos != image.size()) {
        throw std::invalid_argument("incomplete match data");
    }

    const auto *bytes = reinterpret_cast<const uint8_t *>(source.data());
    std::string payload(records);
    std::vector<uint8_t> predicted(image.size());
    pos = 0;

    for (auto [offset, match, literal] : blocks) {
        std::memcpy(predicted.data() + pos, bytes + offset, match);
        if (mode) {
            predict_relocations(predicted.data(), bytes, source.size(), offset, match, int(pos) - int(offset),
                                shifts.data(), mode);
        }

        unsigned gap = 0;
        for (size_t end = pos + match; pos < end; ++pos) {
            uint8_t delta = image[pos] - predicted[pos];
            if (delta) {
                payload.push_back(gap);
                payload.push_back(delta);
                gap = 0;
            } else if (++gap == 255) {
                payload.push_back(255);
                gap = 0;
            }
        }
        payload.push_back(gap);

        payload.append(image.substr(pos, literal));
        pos += literal;
    }

    return payload;
}

PYBIND11_MODULE(encode, module) {
    module.def("encode", [](py::bytes base, py::bytes target, py::bytes controls, unsigned mode) {
        const std::string_view source = base, image = target, records = controls;
        std::string result;
        {
            py::gil_scoped_release release;
            result = encode(source, image, records, mode);
        }

        return py::bytes(result);
    });
}
