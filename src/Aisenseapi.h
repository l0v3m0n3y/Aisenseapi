#ifndef AISENSEAPI_H
#define AISENSEAPI_H

#include <cpprest/http_client.h>
#include <cpprest/json.h>
#include <pplx/pplx.h>
#include <iostream>
#include <string>
#include <vector>

using namespace web;
using namespace web::http;
using namespace web::http::client;

class Aisenseapi {
private:
    std::string api_base = "https://aisenseapi.com/services/v1";
    http_client_config client_config;
    
    http_request create_request(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_request request;
        
        if (method == "GET") {
            request.set_method(methods::GET);
        } else if (method == "POST") {
            request.set_method(methods::POST);
        } else if (method == "PUT") {
            request.set_method(methods::PUT);
        } else if (method == "DEL") {
            request.set_method(methods::DEL);
        }
        
        request.set_request_uri(utility::conversions::to_string_t(endpoint));
        
        // Set headers
        request.headers().add(U("Host"), U("aisenseapi.com"));
        request.headers().add(U("Accept"), U("application/json"));
        request.headers().add(U("User-Agent"), U("Mozilla/5.0 (X11; Linux x86_64; rv:109.0) Gecko/20100101 Firefox/115.0"));
        
        if (!data.empty() && (method == "POST" || method == "PUT")) {
            request.set_body(data);
        }
        
        return request;
    }
    
    std::string build_query_params(const std::map<std::string, std::string>& params) {
        if (params.empty()) return "";
        
        std::string query = "?";
        bool first = true;
        for (const auto& param : params) {
            if (!param.second.empty()) {
                if (!first) query += "&";
                // Кодируем значения параметров
                auto encoded_value = web::uri::encode_data_string(utility::conversions::to_string_t(param.second));
                query += param.first + "=" + utility::conversions::to_utf8string(encoded_value);
                first = false;
            }
        }
        return query;
    }
    
    pplx::task<json::value> make_api_call(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_client client(utility::conversions::to_string_t(api_base), client_config);
        auto request = create_request(endpoint, method, data);

        return client.request(request)
            .then([](http_response response) {
                if (response.status_code() == status_codes::OK) {
                    return response.extract_json();
                } else {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("HTTP Error: ") + utility::conversions::to_string_t(std::to_string(response.status_code())));
                    error_obj[U("success")] = json::value::boolean(false);
                    return pplx::task_from_result(error_obj);
                }
            })
            .then([](pplx::task<json::value> previousTask) {
                try {
                    return previousTask.get();
                } catch (const std::exception& e) {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("Exception: ") + utility::conversions::to_string_t(e.what()));
                    error_obj[U("success")] = json::value::boolean(false);
                    return error_obj;
                }
            });
    }

public:
    Aisenseapi(){
        client_config.set_validate_certificates(false);
    }

    pplx::task<json::value> ip_reverse_lookup(const std::string& ip) {
        return make_api_call("/ip_reverse_lookup/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(ip))),"GET");
    }

    pplx::task<json::value> url_shortener(const std::string& url) {
        return make_api_call("/url_shortener/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(url))),"GET");
    }

    pplx::task<json::value> get_timestamp() {
        return make_api_call("/timestamp","GET");
    }

    pplx::task<json::value> get_microtimestamp() {
        return make_api_call("/microtimestamp","GET");
    }

    pplx::task<json::value> generate_solana_wallet() {
        return make_api_call("/solana/generate_new_wallet","GET");
    }

    pplx::task<json::value> generate_bitcoin_wallet() {
        return make_api_call("/bitcoin/generate_new_wallet","GET");
    }

    pplx::task<json::value> generate_ethereum_wallet() {
        return make_api_call("/ethereum/generate_new_wallet","GET");
    }

    pplx::task<json::value> get_datetimes() {
        return make_api_call("/datetime","GET");
    }

    pplx::task<json::value> get_datetime(const std::string& datetime) {
        return make_api_call("/datetime/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(datetime))),"GET");
    }

    pplx::task<json::value> get_timezones() {
        return make_api_call("/timezones","GET");
    }

    pplx::task<json::value> get_timezone(const std::string& timezone) {
        return make_api_call("/timezones/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(timezone))),"GET");
    }

    pplx::task<json::value> get_swatch_internet_time() {
        return make_api_call("/swatchinternettime","GET");
    }

    pplx::task<json::value> get_random_number() {
        return make_api_call("/random_number","GET");
    }

    pplx::task<json::value> random_number_by_range(int start, int end) {
        return make_api_call("/random_number/" + std::to_string(start) +"/"+ std::to_string(end),"GET");
    }

    pplx::task<json::value> get_random_color() {
        return make_api_call("/random_color","GET");
    }

    pplx::task<json::value> get_random_uuid() {
        return make_api_call("/uuid","GET");
    }

    pplx::task<json::value> get_random_guid() {
        return make_api_call("/guid","GET");
    }

    pplx::task<json::value> get_client_ip() {
        return make_api_call("/client_ip","GET");
    }

    pplx::task<json::value> get_ping() {
        return make_api_call("/ping","GET");
    }

    pplx::task<json::value> get_health() {
        return make_api_call("/health","GET");
    }

    pplx::task<json::value> base64_decode(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/base64_decode","POST",request_body.serialize());
    }

    pplx::task<json::value> base64_encode(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/base64_encode","POST",request_body.serialize());
    }

    pplx::task<json::value> base58_decode(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/base58_decode","POST",request_body.serialize());
    }

    pplx::task<json::value> base58_encode(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/base58_encode","POST",request_body.serialize());
    }

    pplx::task<json::value> base32_decode(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/base32_decode","POST",request_body.serialize());
    }

    pplx::task<json::value> base32_encode(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/base32_encode","POST",request_body.serialize());
    }

    pplx::task<json::value> jwt_decode(const std::string& data,const std::string& secret) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        request_body[U("secret")] = json::value::string(utility::conversions::to_string_t(secret));
        return make_api_call("/jwt_decode","POST",request_body.serialize());
    }

    pplx::task<json::value> jwt_encode(const std::string& data,const std::string& secret) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        request_body[U("secret")] = json::value::string(utility::conversions::to_string_t(secret));
        return make_api_call("/jwt_encode","POST",request_body.serialize());
    }

    pplx::task<json::value> qrcode_decode(const std::string& data) {
        json::value request_body;
        request_body[U("payload")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/qrcode_decode","POST",request_body.serialize());
    }

    pplx::task<json::value> qrcode_encode(const std::string& data) {
        json::value request_body;
        request_body[U("payload")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/qrcode_encode","POST",request_body.serialize());
    }

    pplx::task<json::value> sha1_hash(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/sha1_hash","POST",request_body.serialize());
    }

    pplx::task<json::value> sha512_hash(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/sha512_hash","POST",request_body.serialize());
    }

    pplx::task<json::value> sha256_hash(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/sha256_hash","POST",request_body.serialize());
    }

    pplx::task<json::value> md5_hash(const std::string& data) {
        json::value request_body;
        request_body[U("data")] = json::value::string(utility::conversions::to_string_t(data));
        return make_api_call("/md5_hash","POST",request_body.serialize());
    }

};
#endif
