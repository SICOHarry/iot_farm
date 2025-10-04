#include "main.h"
#include "../Inc/Lora.h"
#include "delay.h"
#include "cJSON.h"

extern UART_HandleTypeDef huart1;

unsigned short tx1_flag;
static uint16_t Lora_address;
char Lora_ID[4] = "-1";
char Lora_name[32] = {0};

void Set_Lora_name(const char *name)
{
    strncpy(Lora_name, name, sizeof(Lora_name) - 1);
    Lora_name[sizeof(Lora_name) - 1] = '\0';
}

void Lora_SetMode(bool M1, bool M0)
{
    HAL_GPIO_WritePin(Lora_M1_GPIO_Port, Lora_M1_Pin, M1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(Lora_M0_GPIO_Port, Lora_M0_Pin, M0 ? GPIO_PIN_SET : GPIO_PIN_RESET);

    DelayMs(100);
}

void Lora_WriteReg(uint8_t reg, uint8_t *data, uint8_t length)
{
    uint8_t command[2 + length];
    command[0] = 0xC0;
    command[1] = reg;
    command[2] = length;
    for (uint8_t i = 0; i < length; i++)
    {
        command[i + 3] = data[i];
    }

    HAL_UART_Transmit(&huart1, command, sizeof(command), 100);
}

void Lora_SetAddr(uint16_t addr)
{
    uint8_t data[2];
    data[0] = (uint8_t)(addr >> 8);
    data[1] = (uint8_t)(addr & 0xFF);
    Lora_SetMode(1, 1);
    Lora_WriteReg(0x00, data, 0x02);
    Lora_SetMode(0, 0);
}

HAL_StatusTypeDef Lora_ReadReg(uint8_t reg, uint8_t *data, uint8_t length)
{
    uint8_t command[3];
    command[0] = 0xC1;
    command[1] = reg;
    command[2] = length;

    uint8_t expected_response_len = 3 + length;
    uint8_t rx_buffer[expected_response_len];

    HAL_StatusTypeDef status;

    status = HAL_UART_Transmit(&huart1, command, 3, 100);
    if (status != HAL_OK)
    {
        return status;
    }

    status = HAL_UART_Receive(&huart1, rx_buffer, expected_response_len, 200);
    if (status == HAL_OK)
    {
        for (uint8_t i = 0; i < length; i++)
        {
            data[i] = rx_buffer[i + 3];
        }
    }

    return status;
}

HAL_StatusTypeDef Lora_Send_All(const char *cmd, const char *ack, uint8_t channel, uint32_t timeout_ms)
{
    size_t cmd_len = strlen(cmd);
    if (cmd_len > 252) {
        return HAL_ERROR;
    }

    uint8_t full_cmd[255];
    full_cmd[0] = 0xFF;
    full_cmd[1] = 0xFF;
    full_cmd[2] = channel;
    memcpy(&full_cmd[3], cmd, cmd_len);

    size_t full_cmd_len = 3 + cmd_len;

    HAL_StatusTypeDef status = HAL_UART_Transmit(&huart1, full_cmd, full_cmd_len, 100);
    if (status != HAL_OK)
    {
        return status;
    }

    if (ack != NULL && timeout_ms > 0)
    {
        size_t ack_len = strlen(ack);
        if (ack_len == 0)
        {
            return HAL_ERROR;
        }

        uint8_t rx_buffer[ack_len + 1];

        status = HAL_UART_Receive(&huart1, rx_buffer, ack_len, timeout_ms);

        if (status == HAL_OK)
        {
            if (memcmp(rx_buffer, ack, ack_len) == 0)
            {
                return HAL_OK;
            }
            else
            {
                return HAL_ERROR;
            }
        }
        else
        {
            return status;
        }
    }
    return HAL_OK;
}

HAL_StatusTypeDef Lora_Send_Gateway(const char *cmd, const char *ack, uint32_t timeout_ms)
{
    size_t cmd_len = strlen(cmd);
    if (cmd_len > 252) {
        return HAL_ERROR;
    }

    uint8_t full_cmd[255];
    full_cmd[0] = 0x00;
    full_cmd[1] = 0x00;
    full_cmd[2] = 0x19;
    memcpy(&full_cmd[3], cmd, cmd_len);

    size_t full_cmd_len = 3 + cmd_len;

    HAL_StatusTypeDef status = HAL_UART_Transmit(&huart1, full_cmd, full_cmd_len, 100);
    if (status != HAL_OK)
    {
        return status;
    }

    if (ack != NULL && timeout_ms > 0)
    {
        size_t ack_len = strlen(ack);
        if (ack_len == 0)
        {
            return HAL_ERROR;
        }

        uint8_t rx_buffer[ack_len + 1];

        status = HAL_UART_Receive(&huart1, rx_buffer, ack_len, timeout_ms);

        if (status == HAL_OK)
        {
            if (memcmp(rx_buffer, ack, ack_len) == 0)
            {
                return HAL_OK;
            }
            else
            {
                return HAL_ERROR;
            }
        }
        else
        {
            return status;
        }
    }
    return HAL_OK;
}

void Lora_Send_Telemetry(TelemetryData* data, int count)
{
    cJSON *root = cJSON_CreateObject();

    cJSON_AddStringToObject(root, "name", Lora_name);
    cJSON_AddStringToObject(root, "ID", Lora_ID);

    cJSON *params = cJSON_CreateObject();
    for (int i = 0; i < count; i++)
    {
        cJSON_AddNumberToObject(params, data[i].key, (double)data[i].value);
    }

    cJSON_AddItemToObject(root, "params", params);

    char *json_str = cJSON_PrintUnformatted(root);

    Lora_Send_Gateway(json_str, NULL, 100);

    cJSON_Delete(root);
    free(json_str);
}

void Lora_Handle_RPC(void)
{
//    char recvBuffer[256];

//    if (Lora_Check_New_Message(recvBuffer, sizeof(recvBuffer))) {
//        char method[50], params[200];
//        if (Parse_RPC_Request(recvBuffer, method, sizeof(method), params, sizeof(params)))
//        {
//            Execute_RPC_Action(method, params);
//        }
//    }
}

HAL_StatusTypeDef Lora_GetConf_HAL(void)
{
    HAL_StatusTypeDef status = HAL_ERROR; // 默认返回错误状态
    cJSON *root = NULL;
    char *json_str = NULL;
    cJSON *json_response = NULL;
    uint8_t rx_buffer[LORA_RX_BUFFER_SIZE];
    uint32_t bytes_received = 0;

    // --- 1. 创建JSON请求 ---
    root = cJSON_CreateObject();
    if (root == NULL) {
        // 内存分配失败
        return HAL_ERROR;
    }

    cJSON_AddStringToObject(root, "name", Lora_name);
    cJSON_AddStringToObject(root, "ID", Lora_ID);

    cJSON *params = cJSON_CreateObject();
    if (params == NULL) {
        status = HAL_ERROR;
        goto cleanup; // 使用goto进行清理，避免代码重复
    }
    cJSON_AddStringToObject(params, "nano", "getaddr");
    cJSON_AddItemToObject(root, "params", params);

    json_str = cJSON_PrintUnformatted(root);
    if (json_str == NULL) {
        status = HAL_ERROR;
        goto cleanup;
    }

    // --- 2. 发送请求并等待响应 (替换了原始的 Lora_Send_All 和 while 循环) ---
    // 假设 channel 0x17, 发送超时100ms
    status = HAL_UART_Transmit(&huart1, (uint8_t*)json_str, strlen(json_str), 100);
    if (status != HAL_OK) {
        goto cleanup;
    }

    // 使用 HAL_UART_Receive 来等待响应，设置一个总超时，例如2秒
    // 注意：这个函数会阻塞，直到收到数据或超时，完美替代了 while(1)
    status = HAL_UART_Receive(&huart1, rx_buffer, LORA_RX_BUFFER_SIZE - 1, 2000);
    if (status != HAL_OK) {
        // 如果不是OK，可能是HAL_TIMEOUT或HAL_ERROR
        goto cleanup;
    }
    
    // 为了安全地解析，确保接收到的字符串是以'\0'结尾的
    bytes_received = huart1.RxXferSize - huart1.RxXferCount; // 精确计算接收到的字节数
    rx_buffer[bytes_received] = '\0';

    // --- 3. 解析JSON响应 ---
    json_response = cJSON_Parse((const char*)rx_buffer);
    if (json_response == NULL) {
        status = HAL_ERROR;
        goto cleanup;
    }

    cJSON *resp_param = cJSON_GetObjectItemCaseSensitive(json_response, "params");
    if (resp_param != NULL && cJSON_IsObject(resp_param))
    {
        // 解析 "address"
        cJSON *address = cJSON_GetObjectItemCaseSensitive(resp_param, "address");
        if (address != NULL && cJSON_IsNumber(address))
        {
            uint16_t new_addr = (uint16_t)address->valueint;
            Lora_address = new_addr;

            // BUGFIX: 使用正确的值而不是cJSON指针来调用函数
            Lora_SetAddr(new_addr);

            // 写入ROM
            // uint8_t adrs_bytes[2] = {(new_addr >> 8) & 0xFF, new_addr & 0xFF};
            // ROM_WriteBytes(0x01, adrs_bytes, 2);
        }

        // 解析 "ID"
        cJSON *id_json = cJSON_GetObjectItemCaseSensitive(resp_param, "ID");
        if (id_json != NULL)
        {
            uint32_t id_val = 0;
            bool id_valid = false;

            if (cJSON_IsString(id_json))
            {
                // BUGFIX: 正确处理字符串类型ID
                strncpy(Lora_ID, id_json->valuestring, sizeof(Lora_ID) - 1);
                Lora_ID[sizeof(Lora_ID) - 1] = '\0';
                // 假设字符串ID也需要转为数字写入ROM
                id_val = (uint32_t)strtoul(id_json->valuestring, NULL, 10);
                id_valid = true;
            }
            else if (cJSON_IsNumber(id_json))
            {
                id_val = (uint32_t)id_json->valueint;
                snprintf(Lora_ID, sizeof(Lora_ID), "%lu", (unsigned long)id_val);
                id_valid = true;
            }

            // BUGFIX: 仅当ID有效时才写入ROM
            // if (id_valid)
            // {
            //     uint8_t id_bytes[4] = {
            //         (id_val >> 24) & 0xFF,
            //         (id_val >> 16) & 0xFF,
            //         (id_val >> 8) & 0xFF,
            //         id_val & 0xFF
            //     };
            //     ROM_WriteBytes(0x02, id_bytes, 4);
            // }
        }
    }
    
    // 如果所有步骤都成功了
    status = HAL_OK;

// --- 4. 清理所有分配的内存 ---
cleanup:
    if (root != NULL) {
        cJSON_Delete(root); // cJSON_Delete 会自动释放 params 和 json_str
    } else if (json_str != NULL) {
        free(json_str); // 如果 root 创建成功但 print 失败，需要手动释放
    }
    
    if (json_response != NULL) {
        cJSON_Delete(json_response);
    }
    
    // Lora_SetAddr(Lora_address); // 这行在原始代码的最后，根据逻辑应该在获取到新地址后就调用
    return status;
}
