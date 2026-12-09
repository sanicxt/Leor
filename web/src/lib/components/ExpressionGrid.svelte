<script lang="ts">
    import { sendCommand, bleState } from "$lib/ble.svelte";

    const expressions = [
        "happy",
        "sad",
        "angry",
        "love",
        "surprised",
        "confused",
        "sleepy",
        "curious",
        "nervous",
        "knocked",
        "glee",
        "worried",
        "focused",
        "annoyed",
        "skeptic",
        "frustrated",
        "unimpressed",
        "suspicious",
        "squint",
        "furious",
        "scared",
        "awe",
        "joy",
        "serene",
        "squeeze",
        "blank",
        "sparkle",
        "uwu",
        "xd",
        "neutral",
        "idle",
    ];
</script>

<div class="grid grid-cols-2 xs:grid-cols-3 sm:grid-cols-4 gap-3">
    {#each expressions as expr}
        <button
            class="bento-button bg-paper text-ink px-2 py-3 capitalize break-words leading-tight min-w-0 hover:bg-ink hover:text-paper disabled:opacity-50 disabled:cursor-not-allowed disabled:hover:bg-paper disabled:hover:text-ink"
            onclick={() => {
                console.log("Button clicked:", expr);
                sendCommand(expr);
            }}
            disabled={!bleState.connected}
        >
            <span>{expr}</span>
        </button>
    {/each}
</div>
