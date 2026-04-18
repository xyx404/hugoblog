---
title: 备忘录
date: 2026-04-17 20:44:00
weight: 1
---

记录一些修改过后的东西。包含 `修改后的 alert`、

---

{{< alert-collapse icon="fire" title="火" cardColor="#e63946" iconColor="#1d3557" textColor="#f1faee" >}}

{{< /alert-collapse >}}

{{< alert-collapse icon="circle-info" title="信息" >}}

{{< /alert-collapse >}}

{{< alert-collapse icon="check" title="这是 √" cardColor="#52C41A" iconColor="#2e6d0f" textColor="#f1faee" >}}

{{< /alert-collapse >}}

---

{{< button href="#button" target="_self" >}}
按钮
{{< /button >}}

---
{{< tabs >}}

    {{< tab label="Windows" >}}
    使用 Chocolatey 安装:

    ```pwsh
    choco install vscode.install
    ```

    或使用 WinGet 安装

    ```pwsh
    winget install -e --id Microsoft.VisualStudioCode
    ```
    {{< /tab >}}

    {{< tab label="macOS" >}}
    ```bash
    brew install --cask visual-studio-code
    ```
    {{< /tab >}}

    {{< tab label="Linux" >}}
    参见[文档](https://code.visualstudio.com/docs/setup/linux#_install-vs-code-on-linux)。
    {{< /tab >}}

{{< /tabs >}}

---

{{< typeit tag=h1 >}}
打字机
{{< /typeit >}}
{{% rtl %}}
- 右边的字
{{% /rtl %}}