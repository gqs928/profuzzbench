// Fuzz the upstream WebSocket++ 0.8.2 HTTP Upgrade and RFC 6455 server parser.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>

#include <websocketpp/processors/hybi13.hpp>
#include <websocketpp/http/request.hpp>
#include <websocketpp/http/response.hpp>
#include <websocketpp/message_buffer/message.hpp>
#include <websocketpp/message_buffer/alloc.hpp>
#include <websocketpp/random/none.hpp>
#include <websocketpp/extensions/permessage_deflate/disabled.hpp>

struct fuzz_config {
  typedef websocketpp::http::parser::request request_type;
  typedef websocketpp::http::parser::response response_type;
  typedef websocketpp::message_buffer::message<
      websocketpp::message_buffer::alloc::con_msg_manager> message_type;
  typedef websocketpp::message_buffer::alloc::con_msg_manager<message_type>
      con_msg_manager_type;
  typedef websocketpp::random::none::int_generator<uint32_t> rng_type;
  struct permessage_deflate_config { typedef fuzz_config::request_type request_type; };
  typedef websocketpp::extensions::permessage_deflate::disabled<
      permessage_deflate_config> permessage_deflate_type;
  static const size_t max_message_size = 16000000;
  static const bool enable_extensions = false;
};

struct parser_setup {
  parser_setup()
      : manager(new fuzz_config::con_msg_manager_type()), processor(false, true, manager, rng) {
    processor.set_max_message_size(fuzz_config::max_message_size);
  }
  websocketpp::lib::error_code ec;
  fuzz_config::con_msg_manager_type::ptr manager;
  fuzz_config::rng_type rng;
  fuzz_config::request_type request;
  fuzz_config::response_type response;
  websocketpp::processor::hybi13<fuzz_config> processor;
};

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  if (size > 1U << 20) return 0;
  parser_setup env;
  std::string input(reinterpret_cast<const char *>(data), size);
  const std::string delimiter = "\r\n\r\n";
  const size_t boundary = input.find(delimiter);
  const size_t header_size = boundary == std::string::npos ? size : boundary + delimiter.size();

  try {
    if (header_size) env.request.consume(input.data(), header_size);
  } catch (const websocketpp::http::exception &) {
    // Malformed request/header syntax is an expected parser rejection, not a
    // process crash. Keep sanitizer failures and unrelated exceptions visible.
    return 0;
  }
  if (!env.request.ready()) return 0;

  if (!websocketpp::processor::is_websocket_handshake(env.request)) return 0;
  env.ec = env.processor.validate_handshake(env.request);
  if (env.ec) return 0;
  env.processor.process_handshake(env.request, "", env.response);

  size_t offset = header_size;
  static const size_t chunk_pattern[] = {1, 2, 7, 3, 19, 5, 31};
  size_t chunk_index = 0;
  while (offset < size) {
    const size_t chunk = std::min(chunk_pattern[chunk_index++ % 7], size - offset);
    const size_t consumed = env.processor.consume(
        reinterpret_cast<uint8_t *>(&input[offset]), chunk, env.ec);
    if (env.ec || consumed == 0) break;
    offset += consumed;
    if (env.processor.ready()) {
      if (!env.processor.get_message()) break;
    }
  }
  return 0;
}
