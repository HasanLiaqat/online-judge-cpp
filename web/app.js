// ============================================================
// app.js — Online Judge Frontend
// Connects HTML to C++ backend via command.txt / state.json
// ============================================================

var currentUser = "";
var currentRole = "";
var currentProblemId = "";
var currentContestId = "";
var contestTimerInterval = null;
var contestEndTime = null;

// ============================================================
// BRIDGE
// ============================================================

function sendCommand(data)
{
    return fetch("http://localhost:8080/command",
    {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify(data)
    }).catch(function(e) { console.error("Bridge error:", e); });
}

function readState()
{
    return fetch("http://localhost:8080/state")
        .then(function(r) { return r.json(); })
        .catch(function(e) { console.error("State error:", e); return null; });
}

// ============================================================
// SCREEN SWITCHER
// ============================================================

function showScreen(name)
{
    var all = document.querySelectorAll(".screen");
    for(var i=0; i<all.length; i++)
    {
        all[i].classList.remove("active");
    }

    var target = document.getElementById("screen-" + name);
    if(target) target.classList.add("active");
}

// ============================================================
// AUTH — LOGIN
// ============================================================

function doLogin()
{
    var username = document.getElementById("login-username").value.trim();
    var password = document.getElementById("login-password").value.trim();

    if(!username || !password)
    {
        showMsg("login-message", "Please fill in both fields.", "error");
        return;
    }

    showMsg("login-message", "Signing in...", "info");

    sendCommand({ action: "login", username: username, password: password });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state) { showMsg("login-message", "Server not responding.", "error"); return; }

            if(state.success === "1")
            {
                currentUser = state.user;
                currentRole = state.role;
                currentContestId = "";
                loadDashboard(state);
            }
            else
            {
                showMsg("login-message", state.message || "Login failed.", "error");
            }
        });
    }, 1500);
}

// ============================================================
// AUTH — REGISTER
// ============================================================

function doRegister()
{
    var username = document.getElementById("reg-username").value.trim();
    var password = document.getElementById("reg-password").value.trim();
    var email = document.getElementById("reg-email").value.trim();
    var role = document.getElementById("reg-role").value;

    if(!username || !password || !email)
    {
        showMsg("register-message", "Please fill in all fields.", "error");
        return;
    }

    showMsg("register-message", "Creating account...", "info");

    sendCommand({ action: "register", username: username, password: password, email: email, role: role });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state) return;

            if(state.success === "1")
            {
                showMsg("register-message", "Account created! Check the C++ terminal for your token.", "success");
                document.getElementById("verify-username").value = username;
                setTimeout(function() { showScreen("verify"); }, 2000);
            }
            else
            {
                showMsg("register-message", state.message || "Registration failed.", "error");
            }
        });
    }, 1500);
}

// ============================================================
// AUTH — VERIFY
// ============================================================

function doVerify()
{
    var username = document.getElementById("verify-username").value.trim();
    var token = document.getElementById("verify-token").value.trim();

    if(!username || !token)
    {
        showMsg("verify-message", "Please fill in both fields.", "error");
        return;
    }

    showMsg("verify-message", "Verifying...", "info");

    sendCommand({ action: "verify", username: username, token: token });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state) return;

            if(state.success === "1")
            {
                showMsg("verify-message", "Account verified! You can now sign in.", "success");
                setTimeout(function() { showScreen("login"); }, 2000);
            }
            else
            {
                showMsg("verify-message", state.message || "Verification failed.", "error");
            }
        });
    }, 1500);
}

// ============================================================
// AUTH — LOGOUT
// ============================================================

function doLogout()
{
    sendCommand({ action: "logout" });
    currentUser = "";
    currentRole = "";
    currentContestId = "";
    stopContestTimer();
    setTimeout(function() { showScreen("login"); }, 500);
}

// ============================================================
// DASHBOARD
// ============================================================

function loadDashboard(state)
{
    document.getElementById("nav-username").textContent = state.user;
    document.getElementById("nav-role-badge").textContent = state.role;
    document.getElementById("nav-score").textContent = state.score || "0";
    document.getElementById("dash-username").textContent = state.user;
    document.getElementById("dash-solved").textContent = state.solved || "0";
    document.getElementById("dash-score").textContent = state.score || "0";

    var adminCard = document.getElementById("admin-card");
    adminCard.style.display = (state.role === "Admin") ? "block" : "none";

    showScreen("dashboard");
}

function showDashboard()
{
    // Use getProfile — no password needed, just refreshes score/solved
    sendCommand({ action: "getProfile" });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(state && state.success === "1")
            {
                loadDashboard(state);
            }
            else
            {
                showScreen("dashboard");
            }
        });
    }, 800);
}

// ============================================================
// PROBLEMS
// ============================================================

// problemsBack — context-aware back button on problems screen
function problemsBack()
{
    // Reset problems screen back to normal state
    var navTitle = document.querySelector("#screen-problems .nav-title");
    if(navTitle) navTitle.textContent = "Problem Bank";

    var backBtn = document.getElementById("problems-back-btn");
    if(backBtn)
    {
        backBtn.textContent = "← Back";
        backBtn.onclick     = showDashboard;
    }

    var timerEl = document.getElementById("contest-problems-timer");
    if(timerEl) timerEl.style.display = "none";

    if(currentContestId)
    {
        viewLeaderboard(currentContestId);
    }
    else
    {
        showDashboard();
    }
}

function showProblems()
{
    // Reset contest context when browsing normally
    currentContestId = "";
    stopContestTimer();

    var navTitle = document.querySelector("#screen-problems .nav-title");
    if(navTitle) navTitle.textContent = "Problem Bank";

    var backBtn = document.getElementById("problems-back-btn");
    if(backBtn)
    {
        backBtn.textContent = "← Back";
        backBtn.onclick = showDashboard;
    }

    var timerEl = document.getElementById("contest-problems-timer");
    if(timerEl) timerEl.style.display = "none";

    document.getElementById("prob-nav-user").textContent = currentUser;

    sendCommand({ action: "getProblems" });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state || !state.problems) return;
            renderProblems(state.problems);
            showScreen("problems");
        });
    }, 1500);
}

function renderProblems(problems)
{
    var tbody = document.getElementById("problems-list");
    tbody.innerHTML = "";

    for(var i=0; i<problems.length; i++)
    {
        var p = problems[i];
        var diff = p.difficulty;
        var cls = "badge-easy";
        if(diff === "Medium") cls = "badge-medium";
        if(diff === "Hard")   cls = "badge-hard";

        var tr = document.createElement("tr");
        tr.setAttribute("data-diff", diff);
        tr.innerHTML =
            "<td>" + p.id + "</td>" +
            "<td>" + p.title + "</td>" +
            "<td><span class='" + cls + "'>" + diff + "</span></td>" +
            "<td><button class='btn-sm' onclick='openProblem(\"" + p.id + "\")'>Solve</button></td>";

        tbody.appendChild(tr);
    }
}

function filterProblems(diff, btn)
{
    var btns = document.querySelectorAll(".filter-btn");
    for(var i=0; i<btns.length; i++) btns[i].classList.remove("active");
    btn.classList.add("active");

    var rows = document.querySelectorAll("#problems-list tr");
    for(var i=0; i<rows.length; i++)
    {
        var d = rows[i].getAttribute("data-diff");
        rows[i].style.display = (diff === "All" || d === diff) ? "" : "none";
    }
}

function openProblem(problemId)
{
    currentProblemId = problemId;

    sendCommand({ action: "getProblem", problemId: problemId });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state || !state.id) return;

            document.getElementById("problem-nav-title").textContent = state.title;
            document.getElementById("problem-timelimit").textContent = state.timeLimit;
            document.getElementById("problem-memlimit").textContent = state.memLimit;
            document.getElementById("problem-description").textContent = state.description;

            var badge = document.getElementById("problem-difficulty-badge");
            badge.textContent = state.difficulty;
            badge.className = "diff-badge " +
                (state.difficulty === "Easy" ? "badge-easy" :
                 state.difficulty === "Medium" ? "badge-medium" : "badge-hard");

            document.getElementById("code-editor").value = "";
            document.getElementById("submit-status").textContent = "";
            updateLineNumbers();

            showScreen("problem");
        });
    }, 1500);
}

// ============================================================
// CODE EDITOR HELPERS
// ============================================================

function updateLineNumbers()
{
    var editor = document.getElementById("code-editor");
    var count = editor.value.split("\n").length;
    var html = "";
    for(var i=1; i<=count; i++) html += i + "\n";
    document.getElementById("line-numbers").textContent = html;
}

function syncScroll()
{
    var ed = document.getElementById("code-editor");
    document.getElementById("line-numbers").scrollTop = ed.scrollTop;
}

// ============================================================
// SUBMIT
// Fixed: sends contestId so leaderboard updates properly
// ============================================================

function doSubmit()
{
    var code = document.getElementById("code-editor").value.trim();

    if(!code)
    {
        document.getElementById("submit-status").textContent = "Write some code first!";
        return;
    }

    document.getElementById("submit-status").textContent = "Submitting and judging...";

    sendCommand(
    {
        action: "submit",
        username: currentUser,
        problemId: currentProblemId,
        contestId: currentContestId,
        code: code
    });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state) return;

            document.getElementById("submit-status").textContent = "";

            if(state.score)
            {
                document.getElementById("nav-score").textContent = state.score;
                document.getElementById("verdict-nav-score").textContent = state.score;
            }

            if(state.solved)
            {
                document.getElementById("dash-solved").textContent = state.solved;
                document.getElementById("dash-score").textContent = state.score || "0";
            }

            showVerdictScreen(state.verdict, state.score || null);
        });
    }, 4000);
}

// ============================================================
// BACK FROM VERDICT — go to contest problems or normal problems
// ============================================================

function backFromVerdict()
{
    if(currentContestId)
    {
        showContestProblems(currentContestId);
    }
    else
    {
        showProblems();
    }
}

function showVerdictScreen(verdict, score)
{
    var icon = document.getElementById("verdict-icon");
    var label = document.getElementById("verdict-text");
    var detail = document.getElementById("verdict-details");

    label.className = "verdict-label";

    if(verdict === "Accepted")
    {
        icon.textContent   = "✅";
        label.textContent  = "Accepted";
        label.classList.add("accepted");
        detail.textContent = "All test cases passed!" +
            (score ? " Your score is now " + score + " pts." : " +100 points added.");
    }
    else if(verdict === "Already Solved")
    {
        icon.textContent = "✅";
        label.textContent = "Already Solved";
        label.classList.add("accepted");
        detail.textContent = "Your solution is correct! But you already solved this problem before, so no extra score is added.";
    }
    else if(verdict === "Wrong Answer")
    {
        icon.textContent = "❌";
        label.textContent = "Wrong Answer";
        label.classList.add("wrong");
        detail.textContent = "Your output did not match expected. Try again.";
    }
    else if(verdict === "Time Limit Exceeded")
    {
        icon.textContent = "⏱";
        label.textContent = "Time Limit Exceeded";
        label.classList.add("tle");
        detail.textContent = "Your solution took too long. Optimise and retry.";
    }
    else if(verdict === "Compilation Error")
    {
        icon.textContent = "⚠️";
        label.textContent = "Compilation Error";
        label.classList.add("ce");
        detail.textContent = "Your code did not compile. Check for syntax errors.";
    }
    else
    {
        icon.textContent = "💥";
        label.textContent = verdict;
        detail.textContent = "Something went wrong with the evaluation.";
    }

    var navScore = document.getElementById("nav-score").textContent;
    document.getElementById("verdict-nav-score").textContent = navScore;

    showScreen("verdict");
}

// ============================================================
// MY SUBMISSIONS
// ============================================================

function showMySubmissions()
{
    sendCommand({ action: "getSubmissions", username: currentUser });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state || !state.submissions)
            {
                document.getElementById("submissions-list").innerHTML =
                    "<tr><td colspan='3' style='text-align:center;color:#8b949e;padding:32px'>No submissions yet.</td></tr>";
                showScreen("submissions");
                return;
            }

            var tbody = document.getElementById("submissions-list");
            tbody.innerHTML = "";

            for(var i=0; i<state.submissions.length; i++)
            {
                var s = state.submissions[i];
                var vc = s.verdict === "Accepted" ? "color:#3fb950;font-weight:600" : "color:#f85149";

                var tr = document.createElement("tr");
                tr.innerHTML =
                    "<td>" + s.problemId + "</td>" +
                    "<td style='" + vc + "'>" + s.verdict + "</td>" +
                    "<td>" + s.passed + " / " + s.total + "</td>";

                tbody.appendChild(tr);
            }

            showScreen("submissions");
        });
    }, 1500);
}

// ============================================================
// CONTESTS
// ============================================================

function showContests()
{
    sendCommand({ action: "getContests" });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state || !state.contests) return;

            var grid = document.getElementById("contests-grid");
            grid.innerHTML = "";

            if(state.contests.length === 0)
            {
                grid.innerHTML = "<p style='color:#8b949e'>No contests available yet.</p>";
                showScreen("contests");
                return;
            }

            for(var i=0; i<state.contests.length; i++)
            {
                var c = state.contests[i];
                var isActive = c.active === "1";
                var statusCls = isActive ? "status-active" : "status-inactive";
                var statusTxt = isActive ? "Active" : "Not Started";

                var card = document.createElement("div");
                card.className = "contest-card";
                card.innerHTML =
                    "<div class='contest-card-name'>" + c.name + "</div>" +
                    "<div class='contest-card-info'>Duration: " + c.duration + " min</div>" +
                    "<span class='contest-card-status " + statusCls + "'>" + statusTxt + "</span>" +
                    "<div class='contest-card-actions'></div>";

                var actions = card.querySelector(".contest-card-actions");

                if(!isActive && currentRole === "Admin")
                {
                    var startBtn = document.createElement("button");
                    startBtn.className   = "btn-sm";
                    startBtn.textContent = "Start Contest";
                    startBtn.onclick = (function(id) { return function() { doStartContest(id); }; })(c.id);
                    actions.appendChild(startBtn);
                }

                if(isActive)
                {
                    var joinBtn = document.createElement("button");
                    joinBtn.className = "btn-sm";
                    joinBtn.textContent = "Join & Solve";
                    joinBtn.onclick = (function(id) { return function() { doJoinContest(id); }; })(c.id);
                    actions.appendChild(joinBtn);

                    var lbBtn = document.createElement("button");
                    lbBtn.className = "btn-sm-outline";
                    lbBtn.textContent = "Leaderboard";
                    lbBtn.onclick = (function(id) { return function() { viewLeaderboard(id); }; })(c.id);
                    actions.appendChild(lbBtn);
                }

                grid.appendChild(card);
            }

            showScreen("contests");
        });
    }, 1500);
}

function showCreateContest() { showScreen("create-contest"); }

function doCreateContest()
{
    var name = document.getElementById("contest-name").value.trim();
    var duration = document.getElementById("contest-duration").value.trim();
    var problems = document.getElementById("contest-problems").value.trim();

    if(!name || !duration)
    {
        showMsg("contest-message", "Name and duration are required.", "error");
        return;
    }

    sendCommand({ action: "createContest", name: name, duration: duration, problems: problems });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state) return;

            if(state.success === "1")
            {
                showMsg("contest-message", "Contest created!", "success");
                setTimeout(showContests, 2000);
            }
            else
            {
                showMsg("contest-message", state.error || "Failed to create contest.", "error");
            }
        });
    }, 1500);
}

function doStartContest(id)
{
    sendCommand({ action: "startContest", contestId: id });
    setTimeout(showContests, 1500);
}

// ============================================================
// JOIN CONTEST
// Joins the contest then loads ONLY that contest's problems
// ============================================================

function doJoinContest(id)
{
    currentContestId = id;

    sendCommand({ action: "joinContest", contestId: id, username: currentUser });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(state && state.success === "1")
            {
                // Load only this contest's problems
                showContestProblems(id);
            }
            else
            {
                // Already joined — just load contest problems
                showContestProblems(id);
            }
        });
    }, 1500);
}

// ============================================================
// SHOW CONTEST PROBLEMS
// Fetches only the problems belonging to the contest
// ============================================================

function showContestProblems(contestId)
{
    currentContestId = contestId;

    sendCommand({ action: "getContestProblems", contestId: contestId });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state || !state.problems) return;

            // Update the problems screen title and navbar
            document.getElementById("prob-nav-user").textContent = currentUser;

            // Show contest name + timer in nav
            var navTitle = document.querySelector("#screen-problems .nav-title");
            if(navTitle) navTitle.textContent = state.contestName || "Contest Problems";

            // Show back-to-contest button instead of back-to-dashboard
            var backBtn = document.querySelector("#screen-problems .btn-back");
            if(backBtn)
            {
                backBtn.textContent = "← Leaderboard";
                backBtn.onclick = function() { viewLeaderboard(currentContestId); };
            }

            // Show live timer in problems navbar
            var timerEl = document.getElementById("contest-problems-timer");
            if(timerEl)
            {
                timerEl.style.display = "block";
                startContestTimer(parseInt(state.remaining || "0"), "contest-problems-timer");
            }

            renderProblems(state.problems);
            showScreen("problems");
        });
    }, 1500);
}

// ============================================================
// LEADERBOARD
// ============================================================

function viewLeaderboard(contestId)
{
    currentContestId = contestId;

    sendCommand({ action: "getLeaderboard", contestId: contestId });

    setTimeout(function()
    {
        readState().then(function(state)
        {
            if(!state) return;

            var tbody = document.getElementById("leaderboard-list");
            tbody.innerHTML = "";

            var entries = state.entries || [];

            if(entries.length === 0)
            {
                tbody.innerHTML = "<tr><td colspan='4' style='text-align:center;color:#8b949e;padding:32px'>No participants yet.</td></tr>";
            }
            else
            {
                for(var i = 0; i < entries.length; i++)
                {
                    var e    = entries[i];
                    var isMe = (e.username === currentUser) ? "style='background:#1c3a2a'" : "";
                    var medal = i === 0 ? "🥇 " : i === 1 ? "🥈 " : i === 2 ? "🥉 " : "";

                    var tr = document.createElement("tr");
                    tr.innerHTML =
                        "<td " + isMe + ">" + e.rank + "</td>" +
                        "<td " + isMe + ">" + medal + e.username +
                        (e.username === currentUser ? " <span style='color:#3fb950;font-size:11px'>(you)</span>" : "") +
                        "</td>" +
                        "<td " + isMe + " style='color:#3fb950;font-weight:600'>" + e.score + "</td>" +
                        "<td " + isMe + ">" + e.solved + "</td>";

                    tbody.appendChild(tr);
                }
            }

            // Show winner banner if contest is over
            var winnerBanner = document.getElementById("winner-banner");

            if(winnerBanner)
            {
                if(state.isOver === "1" && state.winner && state.winner !== "")
                {
                    winnerBanner.style.display = "block";
                    winnerBanner.innerHTML =
                        "🏆 Contest Over! Winner: <strong style='color:#ffd700'>" +
                        state.winner + "</strong> — Congratulations!";
                }
                else if(state.isOver !== "1")
                {
                    winnerBanner.style.display = "none";
                }
            }

            if(state.remaining !== undefined)
            {
                startContestTimer(parseInt(state.remaining));
            }

            showScreen("leaderboard");
        });
    }, 1500);
}
// ============================================================
// LIVE TIMER
// ============================================================

function startContestTimer(remainingSeconds, elementId)
{
    stopContestTimer();

    var targetId = elementId || "contest-timer-display";
    contestEndTime = Date.now() + (remainingSeconds * 1000);

    function tick()
    {
        var now  = Date.now();
        var left = Math.max(0, Math.floor((contestEndTime - now) / 1000));
        var mins = Math.floor(left / 60);
        var secs = left % 60;

        // Update all timer elements (leaderboard + problems page)
        var ids = ["contest-timer-display", "contest-problems-timer"];
        for(var t=0; t<ids.length; t++)
        {
            var el = document.getElementById(ids[t]);
            if(!el) continue;

            el.textContent = pad(mins) + ":" + pad(secs);
            el.className = "timer-badge";

            if(left <= 60) 
                el.className = "timer-badge danger";
            else if(left <= 300) 
                el.className = "timer-badge warning";

            if(left === 0)
            {
                el.textContent = "ENDED";
            }
        }

        if(left === 0) 
            stopContestTimer();
    }

    tick();
    contestTimerInterval = setInterval(tick, 1000);
}

function stopContestTimer()
{
    if(contestTimerInterval)
    {
        clearInterval(contestTimerInterval);
        contestTimerInterval = null;
    }
}

function pad(n) { return n < 10 ? "0" + n : "" + n; }

// ============================================================
// MESSAGE HELPER
// ============================================================

function showMsg(id, text, type)
{
    var el = document.getElementById(id);
    if(!el) return;
    el.textContent = text;
    el.className = "message " + type;
}

// ============================================================
// TAB KEY IN EDITOR
// ============================================================

document.addEventListener("DOMContentLoaded", function()
{
    var editor = document.getElementById("code-editor");
    if(!editor) return;

    editor.addEventListener("keydown", function(e)
    {
        if(e.key === "Tab")
        {
            e.preventDefault();
            var s = this.selectionStart;
            var v = this.value;
            this.value = v.substring(0, s) + "    " + v.substring(this.selectionEnd);
            this.selectionStart = this.selectionEnd = s + 4;
            updateLineNumbers();
        }
    });
});